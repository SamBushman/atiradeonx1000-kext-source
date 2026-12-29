#!/usr/bin/env python3
"""cfg_r3.py (fork H, Dec 28): CFG-complete consumer audit of r3 after a call site. usage: cfg_r3.py IMG SITE [SITE ...]  (SITE = hex address of the bl)
For each site: forward BFS over every instruction path from the return address (bc both edges, b target, bl/bctrl = call: r3 counts as READ-by-callee argument and is then killed by the callee's return, blr = RETURNS r3 to the caller of the calling function (reported, consumer not followed), bctr = INDIRECT (reported)).
r3 effects by mnemonic class (own parser; capstone PPC has no regs_access). Every path outcome is printed; nothing is swallowed."""
import sys,struct,re
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
IMG=sys.argv[1]; SITES=[int(x,16) for x in sys.argv[2:]]
I=e.Img(IMG,0); m=bytes(I.mem); md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
T=[s for s in I.sects if s[0]=='__text'][0]; lo,sz=T[1],T[2]
ins={}
for p in range(lo,lo+sz,4):
    for i in md.disasm(m[p:p+4],p): ins[p]=i
R3=re.compile(r'\br3\b'); GPR=re.compile(r'\br\d+\b')
STORE=('st',); CMP=('cmp','fcmp'); SRC0=('mtctr','mtlr','mtspr','mtcrf','mtcr','mtmsr','mtfsf')
def split(op): return [x.strip() for x in op.split(',')]
def effect(i):
    """returns (reads_r3, writes_r3)"""
    mn=i.mnemonic.rstrip('.'); ops=split(i.op_str) if i.op_str else []
    if mn.startswith(('b','sc','rfi','tw','trap')): return (False,False)   # branches handled by the CFG walker
    if mn in('nop','sync','isync','eieio','lwsync','msync'): return (False,False)
    if mn.startswith('stmw'): k=int(re.match(r'r(\d+)',ops[0]).group(1)); return (k<=3 or bool(R3.search(','.join(ops[1:]))),False)
    if mn.startswith('lmw'): k=int(re.match(r'r(\d+)',ops[0]).group(1)); return (bool(R3.search(','.join(ops[1:]))),k<=3)
    if mn.startswith(STORE) or mn.startswith(CMP) or mn in SRC0 or mn.startswith(('dcb','icb','mtfs')):
        return (bool(R3.search(i.op_str)),False)
    if not ops: return (False,False)
    d=ops[0]; rest=','.join(ops[1:])
    reads=bool(R3.search(rest))
    if mn.startswith('rlwimi') or mn.startswith('rldimi'): reads=reads or d=='r3'
    # load/arith: op0 is the destination (an FPR for lf*, whose 'f' regs never match r3)
    # update-form loads/stores (lwzu etc.) also write the base register, never r3 as dest unless base==r3 (reads already counted)
    writes=(d=='r3')
    if mn.endswith('u') and mn.startswith('l') and rest and R3.search(rest): writes=writes  # base update: r3 stays valid as an address, count as read+write
    if mn in('lwzu','lbzu','lhzu','lhau','lfdu','lfsu','lwzux','lbzux','lhzux','lhaux','lfdux','lfsux') and R3.search(rest): writes=True
    return (reads,writes)
def tgt(i):
    try: return int(i.op_str.split(',')[-1].strip(),16)
    except Exception: return None
def walk(site):
    start=site+4; seen=set(); out={}; work=[start]; steps=0
    while work:
        p=work.pop()
        while True:
            if p in seen: break
            seen.add(p); steps+=1
            i=ins.get(p)
            if i is None: out.setdefault('UNDECODED',[]).append(p); break
            mn=i.mnemonic
            if mn in('blr',): out.setdefault('RETURNED-TO-CALLER(blr)',[]).append(p); break
            if mn in('bctr',): out.setdefault('INDIRECT-bctr',[]).append(p); break
            if mn in('bctrl','blrl'): out.setdefault('READ-AS-ARG-OF-CALL',[]).append(p); break
            if mn in('bl','bla'): out.setdefault('READ-AS-ARG-OF-CALL',[]).append(p); break
            if mn in('b','ba'):
                t=tgt(i)
                if t is None: out.setdefault('UNRESOLVED-b',[]).append(p); break
                p=t; continue
            if mn.startswith('b'):      # conditional: both edges
                t=tgt(i)
                if t is not None: work.append(t)
                else: out.setdefault('UNRESOLVED-bc',[]).append(p)
                p+=4; continue
            r,w=effect(i)
            if r: out.setdefault('READ(%s %s)'%(mn,i.op_str),[]).append(p); break
            if w: out.setdefault('KILLED(%s %s)'%(mn,i.op_str),[]).append(p); break
            p+=4
    return out,steps
for s in SITES:
    i=ins[s]; print('== site 0x%x %s %s -> callee %s'%(s,i.mnemonic,i.op_str,i.op_str))
    out,steps=walk(s); print('   paths: %d distinct terminal events, %d instructions visited'%(sum(len(v) for v in out.values()),steps))
    for k,v in sorted(out.items()): print('   %-48s at %s'%(k,','.join('0x%x'%x for x in v[:8])))
