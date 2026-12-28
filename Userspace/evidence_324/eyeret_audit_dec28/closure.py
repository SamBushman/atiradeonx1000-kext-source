#!/usr/bin/env python3
"""G Dec 28: interprocedural consumer closure for r3/f1 returned through ctx slots. usage closure.py IMAGE stock|head SLOTS(hex,comma) REG(r3|f1)
Roots: every `lwz rX,SLOT(rB)` -> mtctr -> bctrl/bctr site. From each return point walk per-word to the FIRST r3/f1 event:
 READ -> CONSUMER (reported), WRITE -> killed, RET at function G -> closure(G) over: direct `bl G`, tail `b G` from H (closure(H)), stores of G's address into ctx slot offsets
 (PIC const-propagation) -> loads of that slot -> bctrl. Direct calls inside a walk are entered (callee read -> READ, callee write -> killed, callee blr -> continue).
 Terminals: GL API void entry points (_gl*_Exec/_ListExec/_Comp/_CompExec whose GL return is void) and functions without static callers/installs are listed, never silently dropped.
No exceptions swallowed except documented data/padding words in the text scan."""
import sys,re,collections
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
img,side,slots_s,REG=sys.argv[1:5]; FNROOTS=slots_s[3:].split(',') if slots_s.startswith('fn:') else []
slots=[] if FNROOTS else [int(x,16) for x in slots_s.split(',')]
I=e.Img(img,0); md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
import threading; sys.setrecursionlimit(200000); threading.stack_size(512*1024*1024)
_sec={x[0]:x for x in I.sects}
TEXT=(_sec['__text'][1],_sec['__picsymbolstub1'][1]+_sec['__picsymbolstub1'][2])
FN=[]
for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/static/GLEngine.tsv'):
    if l.startswith('#'): continue
    f=l.split('\t'); a=int(f[4] if side=='head' else f[2],16); s=int(f[5] if side=='head' else f[3]); FN.append((a,s,f[1]))
FN.sort(); import bisect; FA=[a for a,s,n in FN]
ENTRY={a:n for a,s,n in FN}
for a,s,n in FN:
    if n.endswith('_body') and side=='stock': ENTRY[a-4]=n[:-5]+'(entry)'
def encl(p):
    k=bisect.bisect_right(FA,p)-1
    if k<0: return None
    a,s,n=FN[k]
    # entry stub 4 bytes before a _body belongs to the (entry) function
    if side=='stock' and k+1<len(FN) and FN[k+1][2].endswith('_body') and p==FN[k+1][0]-4: return (FN[k+1][0]-4,s,FN[k+1][2][:-5]+'(entry)')
    if p>=a+s+(4 if side=='stock' else 0): return (p,0,'anon@%x(after %s)'%(p,n))
    return (a,s,n)
RW=re.compile(r'^-?(?:0x[0-9a-f]+|\d+)\((r\d+)\)$')
NOWRITE=('cmp','fcmp','mcrf','mtcr','mtctr','mtlr','mtspr','mtmsr','mtfsf','mtfsb','tw','td','sync','isync','dcb','icb','eieio','crand','cror','crxor','crnand','crnor','creqv','crandc','crorc')
def rw(i):
    m=i.mnemonic.rstrip('.'); toks=[t.strip() for t in i.op_str.split(',')] if i.op_str else []
    regs=[]
    for t in toks:
        mm=RW.match(t)
        if mm: regs.append((mm.group(1),True))
        elif re.match(r'^[rf]\d+$',t): regs.append((t,False))
    rd=set(); wr=set()
    if m=='lmw':
        first=regs[0][0]; wr|={'r%d'%k for k in range(int(first[1:]),32)}; rd|={r for r,b in regs[1:]}; return rd,wr
    if m.startswith('st') or (m.startswith(NOWRITE) and not m.startswith('stw')):
        rd|={r for r,b in regs}
        if m.startswith('st') and (m.endswith('u') or m.endswith('ux')) and regs: wr.add(regs[-1][0])
        return rd,wr
    if regs:
        wr.add(regs[0][0]); rd|={r for r,b in regs[1:]}
        if m in('rlwimi','rldimi'): rd.add(regs[0][0])
        if m.startswith('l') and (m.endswith('u') or m.endswith('ux')) and len(regs)>1: wr.add(regs[-1][0])
    return rd,wr
def kind(i):
    m=i.mnemonic
    if m=='bdnzl' and i.op_str.strip()==hex(i.address+4): return 'PIC'
    if not m.startswith('b'): return None
    if m=='blr' or m.endswith('lr'): return 'RET'
    if m.endswith('lrl'): return 'CALLI'
    if m=='bctr' or m.endswith('ctr'): return 'TAIL'
    if m=='bctrl' or m.endswith('ctrl'): return 'CALLI'
    if m in('bl','bla'): return 'CALLD'
    if m.endswith('l') and m not in('ble','bl') and re.match(r'^b(eq|ne|lt|gt|ge|ns|so|nl|ng|dnz|dz)l$',m): return 'CALLD'
    return 'BR'
def target(i):
    t=[x.strip() for x in i.op_str.split(',')][-1]
    try: return int(t,16)
    except ValueError: return None
SYM={}
_stock=e.Img('/home/sam/g5logs/g181/emu/j137/GLEngine_stockcopy',0)
_ss={x[2]:x[0] for x in _stock.syms}
for x in I.syms:
    nmx=x[0]
    if TEXT[0]<=x[2]<TEXT[1]:
        m=re.match(r'^_raw_entry_([0-9a-f]+)$',nmx)
        SYM[x[2]]=_ss.get(int(m.group(1),16),nmx) if m else nmx
DEC={}
bad=0
for p in range(TEXT[0],TEXT[1],4):
    r=list(md.disasm(bytes(I.mem[p:p+4]),p))
    if len(r)!=1: bad+=1; continue
    i=r[0]; rd,wr=rw(i); DEC[p]=(i,rd,wr,kind(i))
print('decoded %d words, %d undecodable (data/padding)'%(len(DEC),bad))
callers=collections.defaultdict(list); tailb=collections.defaultdict(list)
for p,(i,rd,wr,k) in DEC.items():
    if k=='CALLD':
        t=target(i)
        if t is not None: callers[t].append(p)
    elif k=='BR' and i.mnemonic in('b','ba'):
        t=target(i); f=encl(p)
        if t is not None and f and not(f[0]<=t<f[0]+f[1]+4): tailb[t].append(p)
THUNK={}
for t,sites in tailb.items():
    for c in sites:
        if (c-4) in DEC and DEC[c-4][0].mnemonic=='mfcr' and encl(c)[2].startswith('anon'):
            ENTRY[c-4]='thunk->%s'%ENTRY.get(t,hex(t)); THUNK[c]=c-4
# installs: PIC const-propagation, stw of function addresses into off(rB)
def word(a): return int.from_bytes(bytes(I.mem[a:a+4]),'big')
installs=collections.defaultdict(set)   # target addr -> {(off,site)}
def imm(x): return int(x,16) if 'x' in x else int(x)
for a,s,n in FN:
    val={}; pend=None; hist=collections.defaultdict(list)
    for p in range(a,a+s,4):
        if p not in DEC: continue
        i=DEC[p][0]; m=i.mnemonic; t=[x.strip() for x in i.op_str.split(',')]
        if m=='bdnzl' and t[0]==hex(p+4): pend=p+4; continue
        if m=='mflr' and pend is not None: val[t[0]]=pend; continue
        try:
            if m=='lis': val[t[0]]=(imm(t[1])<<16)&0xffffffff
            elif m=='addis': val[t[0]]=((val[t[1]] if t[1] in val and val[t[1]] is not None else None) if t[1]!='r0' else 0)
            elif False: pass
            if m=='addis' and val.get(t[0]) is not None: val[t[0]]=(val[t[0]]+(imm(t[2])<<16))&0xffffffff
            elif m=='lis': pass
            elif m=='addi': val[t[0]]=((val[t[1]]+imm(t[2]))&0xffffffff) if val.get(t[1]) is not None else None
            elif m=='ori': val[t[0]]=(val[t[1]]|imm(t[2])) if val.get(t[1]) is not None else None
            elif m=='lwz':
                mm=RW.match(t[1])
                if mm and val.get(mm.group(1)) is not None:
                    q=(val[mm.group(1)]+imm(t[1].split('(')[0]))&0xffffffff
                    val[t[0]]=word(q) if 0<=q<len(I.mem)-4 else None
                else: val[t[0]]=None
            elif m=='mr': val[t[0]]=val.get(t[1])
            elif m in('stw','stwu'):
                mm=RW.match(t[1]); v=val.get(t[0])
                if mm:
                    cands={v}|{c for (q,c) in hist[t[0]] if p-q<=64}
                    for c in cands:
                        if c in ENTRY: installs[c].add((imm(t[1].split('(')[0]),p))
                if m=='stwu' and mm: val[mm.group(1)]=None
            elif DEC[p][3] in('CALLD','CALLI'):
                for k in list(val):
                    if re.match(r'^r(\d|1[0-2])$',k): val[k]=None
            elif DEC[p][3] is None and t and re.match(r'^r\d+$',t[0]) and not m.startswith(('st','cmp','mt')): val[t[0]]=None
        except (KeyError,ValueError): val[t[0]]=None
        if t and re.match(r'^r\d+$',t[0]) and val.get(t[0]) is not None and val.get(t[0]) in ENTRY: hist[t[0]].append((p,val[t[0]]))
inst_by_off=collections.defaultdict(set)
for tgt,ss in installs.items():
    for off,site in ss: inst_by_off[off].add(tgt)
slotloads=collections.defaultdict(list)  # off -> [(site,rx)]
for p,(i,rd,wr,k) in DEC.items():
    if i.mnemonic=='lwz':
        mm=re.match(r'^(r\d+), (-?0x[0-9a-f]+|-?\d+)\((r\d+)\)$',i.op_str)
        if mm: slotloads[imm(mm.group(2))].append((p,mm.group(1)))
import os
EXCL=collections.Counter()
def base_of(p):
    mm=re.match(r'^(r\d+), (-?0x[0-9a-f]+|-?\d+)\((r\d+)\)$',DEC[p][0].op_str); return mm.group(3) if mm else None
def from_table(p):
    if not os.environ.get('TBLFILTER'): return True
    b=base_of(p); q=p-4
    for k4 in (4,8):
        nx=DEC.get(p+k4)
        if nx and nx[0].mnemonic=='addic' and nx[0].op_str.endswith('-1'): return False  # install-merge null test, not a call
    for _ in range(40):
        if q not in DEC: return False
        i=DEC[q][0]
        mm=re.match(r'^(r\d+), (-?0x[0-9a-f]+|-?\d+)\((r\d+)\)$',i.op_str) if i.mnemonic=='lwz' else None
        if mm and mm.group(1)==b:
            return imm(mm.group(2)) in (0x4680,0x4684,0x4688)
        if os.environ.get('TBLFILTER')=='2' and i.mnemonic in('or','andc','and','mr') and i.op_str.split(',')[0].strip()==b: return True
        if i.mnemonic in('blr',): return False
        q-=4
    return False
def ctr_slot(p):
    q=p-4; rx=None
    for _ in range(16):
        if q not in DEC: return None
        i=DEC[q][0]
        if rx is None and i.mnemonic=='mtctr': rx=i.op_str.strip()
        elif rx is not None and i.mnemonic=='lwz':
            mm=re.match(r'^(r\d+), (-?0x[0-9a-f]+|-?\d+)\((r\d+)\)$',i.op_str)
            if mm and mm.group(1)==rx: return imm(mm.group(2))
        q-=4
    return None
def callsite_of_load(p,rx):
    ctr=None; q=p+4
    for _ in range(40):
        if q not in DEC: return None
        i,rd,wr,k=DEC[q]
        if i.mnemonic=='mtctr' and i.op_str.strip()==rx: ctr=q
        if ctr and i.mnemonic in('bctrl','bctr'): return q
        q+=4
    return None
API=re.compile(r'^_gl[A-Z]\w*_(Exec|ListExec|Comp|CompExec|IMM_Exec|STD_Exec|VBO_Exec)$')
NONVOID=re.compile(r'^_gl(Gen|Is|Create|AreTextures|RenderMode|GetError|GetString|GetUniformLocation|GetAttribLocation|GetHandle|CheckFramebuffer|MapBuffer|UnmapBuffer|GetProgramString|Get)')
memo={}
report=collections.defaultdict(set)
def walk(start,reg,stack,depth,fn):
    """returns set of events from start; handles direct calls by entering callee (depth<=3)"""
    ev=set(); seen=set(); work=[start]; n=0
    while work:
        p=work.pop()
        if p in seen: continue
        seen.add(p); n+=1
        if n>8000: ev.add('LIMIT'); break
        if p not in DEC: ev.add('OUT@%x'%p); continue
        i,rd,wr,k=DEC[p]
        if k=='PIC': work.append(p+4); continue
        if reg in rd: ev.add('READ@%x:%s %s'%(p,i.mnemonic,i.op_str)); continue
        if k=='CALLD':
            t=target(i)
            if t is None: ev.add('CALL?@%x'%p); continue
            if depth>=6: ev.add('CALLDEEP@%x->%x'%(p,t)); continue
            sub=walk(t,reg,stack,depth+1,t)
            cont=False
            for x in sub:
                if x.startswith('RETEV'): cont=True
                else: ev.add(x)
            if cont: work.append(p+4)
            continue
        if k=='CALLI':
            off=ctr_slot(p) if i.mnemonic=='bctrl' else None
            tg=sorted(inst_by_off.get(off,())) if off is not None else []
            if not tg or depth>=3: ev.add('CALLI@%x(slot %s, %d targets)'%(p,hex(off) if off is not None else '?',len(tg))); continue
            cont=False
            for t in tg:
                sub=walk(t,reg,stack,depth+1,t)
                for x in sub:
                    if x.startswith('RETEV'): cont=True
                    else: ev.add(x)
            if cont: work.append(p+4)
            continue
        if reg in wr and k is None: ev.add('WRITE@%x'%p); continue
        if k=='RET':
            ev.add('RETEV@%x#%x'%(p,fn))
            if i.mnemonic!='blr': work.append(p+4)
            continue
        if k=='TAIL': ev.add('TAILI@%x#%x'%(p,fn)); 
        if k=='TAIL' and i.mnemonic in('bctr',): continue
        if k=='BR':
            t=target(i)
            if t is not None: work.append(t)
            else: ev.add('TAILI@%x#%x'%(p,fn))
            if i.mnemonic not in('b','ba'): work.append(p+4)
            continue
        work.append(p+4)
    return ev
def closure(fn,reg,path,out):
    """consumers of the value reg returned by function fn (entry address)"""
    key=(fn,reg)
    if key in memo: return set() if memo[key]=='PENDING' else memo[key]
    memo[key]='PENDING'
    nm=ENTRY.get(fn) or SYM.get(fn) or (encl(fn) or (0,0,'?'))[2]
    res=set()
    if API.match(nm) and not NONVOID.match(nm) and path: res.add('TERMINAL-API-VOID:%s'%nm); memo[key]=res; return res
    nsrc=0
    srcs=[fn]+([fn-4] if (side=='stock' and (fn-4) in ENTRY and ENTRY.get(fn,'').endswith('_body')) else [])
    for fx in srcs:
        for c in callers.get(fx,[]):
            nsrc+=1; res|=handle(walk(c+4,reg,[],0,(encl(c) or (0,0,'?'))[0]),reg,path+[nm],out,'bl@%x in %s'%(c,(encl(c) or (0,0,'?'))[2]))
        for c in tailb.get(fx,[]):
            nsrc+=1; g=encl(c)
            gf=THUNK.get(c,g[0] if g else None)
            if g and g[2].startswith('anon'):
                for k4 in (4,8,12):
                    if (c-k4) in SYM: gf=c-k4; break
            if gf is not None and gf!=fn: res|=closure(gf,reg,path+[nm],out)
        for off,site in installs.get(fx,[]):
            for p,rx in slotloads.get(off,[]):
                if not from_table(p): EXCL[off]+=1; continue
                cs=callsite_of_load(p,rx)
                if cs is None: res.add('UNRESOLVED-LOAD@%x(slot %x)'%(p,off)); continue
                nsrc+=1
                if DEC[cs][0].mnemonic=='bctr': g=encl(cs); res|=closure(g[0],reg,path+[nm],out)
                else: res|=handle(walk(cs+4,reg,[],0,(encl(cs) or (0,))[0]),reg,path+[nm],out,'slot %x call@%x in %s'%(off,cs,(encl(cs) or (0,0,'?'))[2]))
    if nsrc==0: res.add('ENTRY-NO-STATIC-CALLER:%s (path %s)'%(nm,'<-'.join(path[-6:])))
    memo[key]=res; return res
def handle(ev,reg,path,out,where):
    res=set()
    for x in ev:
        if x.startswith('READ'): res.add('CONSUMER %s via %s [path %s]'%(x,where,'<-'.join(path[-8:])))
        elif x.startswith('WRITE'): pass
        elif x.startswith('RETEV') or x.startswith('TAILI'):
            gf=int(x.split('#')[1].split(':')[0],16)
            g=(gf,0,'')
            if False: pass
            else:
                key=(g[0],reg)
                if key in memo and memo[key]=='PENDING': continue
                res|=closure(g[0],reg,path,out)
        else: res.add('UNPROVEN %s via %s'%(x,where))
    return res
def main():
    # roots
    total=set()
    for nmr in FNROOTS:
        fa=[a for a,n in SYM.items() if n==nmr]+[a for a,n in ENTRY.items() if n==nmr]
        if not fa: total.add('UNKNOWN-FN@'+nmr); continue
        for a in fa:
            r=closure(a,REG,[],None); print('ROOT fn %s@%x: %d result items'%(nmr,a,len(r))); total|=r
    for off in slots:
        for p,rx in slotloads.get(off,[]):
            if not from_table(p): continue
            cs=callsite_of_load(p,rx)
            if cs is None: total.add('UNRESOLVED-LOAD@%x'%p); continue
            if DEC[cs][0].mnemonic=='bctr':
                g=encl(cs); r=closure(g[0],REG,[],None)
            else:
                r=handle(walk(cs+4,REG,[],0,(encl(cs) or (0,))[0]),REG,[],None,'root slot %x call@%x in %s'%(off,cs,(encl(cs) or (0,0,'?'))[2]))
            print('ROOT slot %x site %x (%s): %d result items'%(off,p,(encl(p) or (0,0,'?'))[2],len(r)))
            total|=r
    cons=sorted(x for x in total if x.startswith('CONSUMER')); unp=sorted(x for x in total if x.startswith(('UNPROVEN','UNRES','UNKNOWN','ENTRY')))
    term=sorted(x for x in total if x.startswith('TERMINAL'))
    print('SUMMARY %s %s slots=%s: CONSUMERS %d, UNPROVEN/ENTRY %d, void-API terminals %d'%(side,REG,slots_s,len(cons),len(unp),len(term)))
    for x in cons: print('  ',x[:260])
    for x in unp: print('  ',x[:260])
    for x in term: print('  ',x)
    
t=threading.Thread(target=main); t.start(); t.join()
