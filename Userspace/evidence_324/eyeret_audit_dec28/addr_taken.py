#!/usr/bin/env python3
"""G Dec 28: PIC-aware address-taken scan. For every function in static/GLEngine.tsv ranges, constant-propagate PIC registers (bdnzl-next + mflr) through addis/addi/ori/lwz-from-image, and report each place a constant equal to a function start is materialised and where it is stored (stw rS, off(rB) with the stored offset).
usage addr_taken.py IMAGE stock|head [REGEX of target function names]"""
import sys,re
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
img,side=sys.argv[1],sys.argv[2]; rx=re.compile(sys.argv[3]) if len(sys.argv)>3 else None
I=e.Img(img,0); md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
FN=[]
for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/static/GLEngine.tsv'):
    if l.startswith('#'): continue
    f=l.split('\t'); a=int(f[4] if side=='head' else f[2],16); s=int(f[5] if side=='head' else f[3]); FN.append((a,s,f[1]))
FN.sort(); START={a:n for a,s,n in FN}
for a,s,n in FN:
    if n.endswith('_body'): START[a-4]=n[:-5]+'(entry)'
def word(a): return int.from_bytes(bytes(I.mem[a:a+4]),'big')
def s16(x): return x-0x10000 if x&0x8000 else x
res=[]
for a,s,n in FN:
    val={}  # reg -> known constant
    pend=None
    for p in range(a,a+s,4):
        r=list(md.disasm(bytes(I.mem[p:p+4]),p))
        if len(r)!=1: continue
        i=r[0]; m=i.mnemonic; t=[x.strip() for x in i.op_str.split(',')]
        if m=='bdnzl' and t[0]==hex(p+4): pend=p+4; continue
        if m=='mflr' and pend is not None: val[t[0]]=pend; continue
        def imm(x): return int(x,16) if 'x' in x else int(x)
        try:
            if m=='addis': val[t[0]]=((val[t[1]] if t[1] in val else 0 if t[1]=='r0' else None) or None) and (val[t[1]]+(imm(t[2])<<16))&0xffffffff or (((imm(t[2])<<16)&0xffffffff) if t[1]=='r0' else None)
            elif m=='lis': val[t[0]]=(imm(t[1])<<16)&0xffffffff
            elif m=='addi': val[t[0]]=((val[t[1]]+imm(t[2]))&0xffffffff) if t[1] in val else None
            elif m in('ori',): val[t[0]]=(val[t[1]]|imm(t[2])) if t[1] in val else None
            elif m=='lwz':
                mm=re.match(r'^(-?0x[0-9a-f]+|-?\d+)\((r\d+)\)$',t[1])
                if mm and mm.group(2) in val and val[mm.group(2)] is not None:
                    q=(val[mm.group(2)]+imm(mm.group(1)))&0xffffffff
                    val[t[0]]=word(q) if q+4<=len(I.mem) else None
                else: val[t[0]]=None
            elif m=='mr': val[t[0]]=val.get(t[1])
            elif m.startswith('st') or m.startswith(('cmp','fcmp','mt','b','nop','sync','isync')):
                if m in('stw','stwu'):
                    mm=re.match(r'^(-?0x[0-9a-f]+|-?\d+)\((r\d+)\)$',t[1])
                    v=val.get(t[0])
                    if mm and v in START and (rx is None or rx.search(START[v])): res.append((n,p,START[v],'stw '+t[1]))
                if m in('bl','bla','bctrl','blrl'):
                    for k in list(val): 
                        if k in ['r%d'%q for q in range(0,13)]: val[k]=None
                continue
            elif t and t[0].startswith('r'): val[t[0]]=None
        except TypeError: val[t[0]]=None
        v=val.get(t[0]) if t and t[0].startswith('r') else None
        if v in START and (rx is None or rx.search(START[v])) and m in('addi','ori','lwz','addis','mr'):
            res.append((n,p,START[v],'materialised via %s %s'%(m,i.op_str)))
for n,p,tg,how in res: print('%s @%x -> %s : %s'%(n,p,tg,how))
print('TOTAL',len(res))
