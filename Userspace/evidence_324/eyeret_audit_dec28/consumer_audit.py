#!/usr/bin/env python3
"""G Dec 28: consumer audit for interpolator slot users (per-word capstone decode with register read/write sets, CFG walk from each return point to the
FIRST r3 / f1 event). usage: consumer_audit.py IMAGE SLOTS(hex,comma) [--wrappers ADDR,ADDR]
Events per register: READ@a (used as source before any write), WRITE@a (killed first), RET@a (blr: value forwarded to the caller), TAIL@a (bctr/out-of-image),
CALL@a (bl/bctrl: callee may take it as an argument: UNPROVEN until the callee is checked), LIMIT (walk cut). Never swallows decode errors."""
import sys,re
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
from capstone.ppc import *
img=sys.argv[1]; HEAD=('rebuilt' in img); slots=[int(x,16) for x in sys.argv[2].split(',')]
wr=[int(x,16) for x in sys.argv[sys.argv.index('--wrappers')+1].split(',')] if '--wrappers' in sys.argv else []
I=e.Img(img,0); md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN); md.detail=True
TEXT=(0x1000,0x110000)
cache={}
NOWRITE=('cmp','fcmp','mcrf','mtcr','mtctr','mtlr','mtspr','mtmsr','mtfsf','mtfsb','tw','td','sync','isync','dcb','icb','eieio','crand','cror','crxor','crnand','crnor','creqv','crandc','crorc')
UPD=re.compile(r'^(l|st)(b|h|w|fs|fd|ha)zu?x?$')
def rw(i):
    m=i.mnemonic.rstrip('.'); toks=[t.strip() for t in i.op_str.split(',')] if i.op_str else []
    regs=[]  # (reg, is_mem_base)
    for t in toks:
        mm=re.match(r'^-?(?:0x[0-9a-f]+|\d+)\((r\d+)\)$',t)
        if mm: regs.append((mm.group(1),True))
        elif re.match(r'^[rf]\d+$',t): regs.append((t,False))
    rd=set(); wr=set()
    if m=='lmw':
        first=regs[0][0]; wr|={'r%d'%k for k in range(int(first[1:]),32)}; rd|={r for r,b in regs[1:]}; return rd,wr
    if m.startswith('st') or m.startswith(NOWRITE) and not m.startswith('stw') :
        rd|={r for r,b in regs}
        if m.startswith('st') and (m.endswith('u') or m.endswith('ux')) and regs: wr.add(regs[-1][0])
        return rd,wr
    if regs:
        wr.add(regs[0][0]); rd|={r for r,b in regs[1:]}
        if m in('rlwimi','rldimi','rlwimi.'): rd.add(regs[0][0])
        if m.startswith('l') and (m.endswith('u') or m.endswith('ux')) and len(regs)>1: wr.add(regs[-1][0])
    return rd,wr
def dec(p):
    if p in cache: return cache[p]
    r=list(md.disasm(bytes(I.mem[p:p+4]),p))
    if len(r)!=1: raise SystemExit('undecodable word at %x: %s'%(p,bytes(I.mem[p:p+4]).hex()))
    i=r[0]; rd,wrt=rw(i); cache[p]=(i,rd,wrt); return cache[p]
BR=re.compile(r'^b(l|a|la|c|eq|ne|lt|gt|le|ge|ns|so|nl|ng|dnz|dz|dnzt|dnzf|dzt|dzf|t|f)*(lr|ctr)?(l)?$')
def kind(i):
    m=i.mnemonic
    if m=='bdnzl' and i.op_str.strip()==hex(i.address+4): return 'PIC'
    if not m.startswith('b') or m in('bcdadd',): return None
    link=m.endswith('l') and m not in('ble','bl') or m in('bl','bla','bctrl','blrl')
    if m in('ble','bl','bla'): link = m!='ble'
    if m=='ble': link=False
    if m.endswith('lr') or m=='blr': return 'RET'
    if m.endswith('lrl'): return 'CALL'
    if m.endswith('ctr'): return 'TAIL'
    if m.endswith('ctrl'): return 'CALL'
    return 'CALLD' if (link and m not in('ble',)) else 'BR'
def target(i):
    t=[x.strip() for x in i.op_str.split(',')][-1]
    try: return int(t,16)
    except ValueError: return None
def walk(start,reg):
    ev=set(); seen=set(); stack=[start]; n=0
    while stack:
        p=stack.pop()
        if p in seen: continue
        seen.add(p); n+=1
        if n>6000: ev.add('LIMIT'); break
        if not(TEXT[0]<=p<TEXT[1]): ev.add('TAIL@%x'%p); continue
        i,rd,wrt=dec(p); k=kind(i)
        if k in('CALL','CALLD'):
            ev.add('CALL@%x'%p); continue
        if k=='PIC': stack.append(p+4); continue
        if reg in rd and k is None: ev.add('READ@%x:%s %s'%(p,i.mnemonic,i.op_str)); continue
        if reg in rd and k is not None: ev.add('READ@%x:%s %s'%(p,i.mnemonic,i.op_str)); continue
        if reg in wrt and k is None: ev.add('WRITE@%x'%p); continue
        if k=='RET': ev.add('RET@%x'%p)
        if k=='TAIL': ev.add('TAIL@%x'%p)
        if k in('RET','TAIL'):
            if i.mnemonic in('blr','bctr'): continue
            stack.append(p+4); continue
        if k=='BR':
            t=target(i)
            if t is not None: stack.append(t)
            else: ev.add('TAIL@%x'%p)
            if i.mnemonic not in('b','ba'): stack.append(p+4)
            continue
        stack.append(p+4)
    return ev
def sites():
    out=[]
    bad=0
    for p in range(*TEXT)[::4]:
        r=list(md.disasm(bytes(I.mem[p:p+4]),p))
        if len(r)!=1: bad+=1; continue
        i=r[0]
        if i.mnemonic=='lwz':
            m=re.match(r'(r\d+), (-?0x[0-9a-f]+|-?\d+)\((r\d+)\)',i.op_str)
            if m and int(m.group(2),0)  in slots: out.append((p,m.group(1),int(m.group(2),0)))
    print('scan: %d undecodable words in text range (data/padding), not sites'%bad)
    return out
def classify(evs):
    if any(x.startswith(('READ','CALL','TAIL','RET','LIMIT')) for x in evs): 
        if all(x.startswith('WRITE') for x in evs): return 'KILLED'
        return 'CHECK'
    return 'KILLED'
res=[]
for p,rx,off in sites():
    # forward from load to the first mtctr rx then bctr/bctrl (linear, up to 40 words)
    ctr=None; q=p+4
    for _ in range(40):
        i,rd,wrt=dec(q)
        if i.mnemonic=='mtctr' and i.op_str.strip()==rx: ctr=q
        k=kind(i)
        if ctr and i.mnemonic in('bctrl','bctr'): break
        if rx in wrt and not(i.mnemonic=='mtctr'): 
            if ctr is None: break
        q+=4
    else: q=None
    if q is None or dec(q)[0].mnemonic not in('bctrl','bctr') or ctr is None:
        print('%x slot+%x via %s: NO-BCTRL-FOUND (loaded value not called linearly) -> UNPROVEN'%(p,off,rx)); res.append(('UNPROVEN',p)); continue
    i=dec(q)[0]
    if i.mnemonic=='bctr':
        print('%x slot+%x call@%x TAIL-CALL (bctr): r3/f1 forwarded to our caller -> UNPROVEN until callers audited'%(p,off,q)); res.append(('TAIL',p)); continue
    r3=walk(q+4,'r3'); f1=walk(q+4,'f1')
    print('%x slot+%x bctrl@%x r3: %s | f1: %s'%(p,off,q,sorted(r3),sorted(f1)))
    res.append((classify(r3)+'/'+classify(f1),p))
print('SUMMARY',len(res),{k:sum(1 for r in res if r[0]==k) for k in {r[0] for r in res}})

import os
if os.environ.get('NOTRANS'): sys.exit(0)
# ---- transitive: enclosing functions of forwarded (RET/TAIL) events and their callers ----
FN=[]
for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/static/GLEngine.tsv'):
    if l.startswith('#'): continue
    f=l.split('\t'); a=int(f[4] if HEAD else f[2],16); sz=int(f[5] if HEAD else f[3]); FN.append((a,sz,f[1]))
FN.sort()
def encl(p):
    best=None
    for a,sz,n in FN:
        if a<=p: best=(a,sz,n)
        else: break
    return best
words=None
def callers(fa):
    """direct bl/b to fa, and data/text words equal to fa (address-taken)"""
    out=[]; refs=[]
    for p in range(TEXT[0],TEXT[1],4):
        r=list(md.disasm(bytes(I.mem[p:p+4]),p))
        if len(r)!=1: continue
        i=r[0]
        if i.mnemonic in('bl','b') and target(i)==fa: out.append((p,i.mnemonic))
    for p in range(0x1000,len(I.mem)-3,4):
        if int.from_bytes(bytes(I.mem[p:p+4]),'big')==fa: refs.append(p)
    return out,refs
def trans(fa,depth,seen):
    a,sz,n=encl(fa); 
    if fa in seen or depth>3: print('  '*depth+'(depth/seen cut at %s)'%n); return
    seen.add(fa)
    cs,refs=callers(fa)
    print('  '*depth+'%s @%x: %d direct callers, %d address-taken words %s'%(n,fa,len(cs),len(refs),[hex(x) for x in refs[:6]]))
    for p,m in cs:
        if m=='b': print('  '*depth+'  tail-branch (b) from %x -> forwarded, UNPROVEN'%p); continue
        e3=walk(p+4,'r3'); e1=walk(p+4,'f1')
        print('  '*depth+'  bl@%x in %s r3:%s f1:%s'%(p,encl(p)[2],sorted(e3),sorted(e1)))
        for ev in sorted(e3|e1):
            if ev.startswith(('RET','TAIL')) :
                q=encl(p)[0]
                print('  '*depth+'   forwarded again through %s'%encl(p)[2]); trans(q,depth+1,seen); break
print('--- transitive audit of functions that forward r3/f1 from a slot call (walk reached blr/bctr/out-of-function) ---')
fwd={}
for p,rx,off in sites():
    q=p+4
    while dec(q)[0].mnemonic not in('bctrl','bctr'): q+=4
    if dec(q)[0].mnemonic=='bctr': fwd.setdefault(encl(p)[0],[]).append('bctr@%x'%q); continue
    for reg in('r3','f1'):
        ev=walk(q+4,reg)
        if any(x.startswith(('RET','TAIL')) for x in ev): fwd.setdefault(encl(p)[0],[]).append('%s from site %x'%(reg,p))
for fa,why in sorted(fwd.items()):
    print('FORWARDER %s @%x: %s'%(encl(fa)[2],fa,'; '.join(why)))
    trans(fa,1,set())
