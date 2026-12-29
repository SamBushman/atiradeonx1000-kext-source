#!/usr/bin/env python3
"""ctrback.py (G, Dec 29): backward-slice EVERY mtctr in the GLEngine __text: does the CTR value derive (through <=4 loads/copies, linear backward window 120 insns, crossing no unconditional blr) from a load of ctx+0x4680/0x4684 (dispatch table pointers)?
usage: ctrback.py IMG   -> prints totals, and every mtctr whose slice reaches 0x4680/0x4684 (with the slot displacement if a lwz d(rB) is on the chain)."""
import sys,re
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
I=e.Img(sys.argv[1],0); m=bytes(I.mem); md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
T=[s for s in I.sects if s[0]=='__text'][0]; lo,sz=T[1],T[2]
ins=[]
for p in range(lo,lo+sz,4):
    i=list(md.disasm(m[p:p+4],p)); ins.append(i[0] if i else None)
R=re.compile(r'r\d+')
def defs(i):
    # register defined by instruction (first operand) for common non-store, non-compare, non-branch forms
    if i is None: return None
    mn=i.mnemonic
    if mn.startswith(('st','cmp','b','mt','sc','tw','dcb','icb','sync','isync','eieio','mcrf','cr')) and mn!='mtctr': return None
    if mn.startswith('mtctr'): return None
    o=i.op_str.split(',')[0].strip()
    return o if o.startswith('r') else None
def slice_(k,reg,depth,seen):
    """walk back from index k-1; find def of reg; return list of chain descriptions that end at 0x4680/0x4684 loads"""
    res=[]
    steps=0
    for q in range(k-1,max(k-120,0),-1):
        j=ins[q]
        if j is None: break
        if j.mnemonic in ('blr',) : break
        if defs(j)==reg:
            mn=j.mnemonic; ops=[x.strip() for x in j.op_str.split(',')]
            mm=re.match(r'^(-?(?:0x)?[0-9a-fA-F]+)\((r\d+)\)$',ops[1]) if len(ops)>1 else None
            if mn in ('lwz','lwzu') and mm:
                d=int(mm.group(1),0); b=mm.group(2)
                if d in (0x4680,0x4684): res.append(('PTR',lo+4*q,d,[]))
                elif depth>0:
                    for r in slice_(q,b,depth-1,seen):
                        res.append(('SLOT',lo+4*q,d,[r]))
            elif mn in ('lwzx',) and depth>0:
                for r in slice_(q,ops[1],depth-1,seen)+slice_(q,ops[2],depth-1,seen): res.append(('SLOTX',lo+4*q,None,[r]))
            elif mn in ('mr',) and depth>0: res+=slice_(q,ops[1],depth-1,seen)
            elif mn in ('addi','add','addis','or','ori') and depth>0:
                for o in ops[1:]:
                    if o.startswith('r'): res+=slice_(q,o,depth-1,seen)
            break
    return res
tot=0; hit=[]
for k,i in enumerate(ins):
    if i is not None and i.mnemonic=='mtctr':
        tot+=1; r=slice_(k,i.op_str.strip(),4,set())
        if r: hit.append((lo+4*k,r))
print('mtctr sites:',tot,' reaching ctx+0x4680/0x4684 within 4 steps:',len(hit))
def fmt(c): 
    t,a,d,sub=c; return '%s@%x%s'%(t,a,'' if d is None else ' d=%d'%d)+(' <- '+' | '.join(fmt(s) for s in sub) if sub else '')
for p,r in hit: print('  mtctr@%x: '%p+' ; '.join(fmt(c) for c in r))
