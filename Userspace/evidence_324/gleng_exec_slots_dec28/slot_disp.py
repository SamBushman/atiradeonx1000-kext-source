#!/usr/bin/env python3
"""Per-slot table displacement: for every PIC load of a function-address slot inside _gliExecDispatchTable/_gleNewList/_gliCompDispatchTable/_gliInitDispatchTable
find the following `stw reg,D(base)` (window 20 instr, following the stock image's forward branch) = dispatch table displacement D.  out: gle_slot_disp.tsv
usage: slot_disp.py PICLOADS.tsv OUT.tsv"""
import sys,re
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
I=e.Img('j137/GLEngine_stockcopy',0); md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
T=[s for s in I.sects if s[0]=='__text'][0]; ins={}
for p in range(T[1],T[1]+T[2],4):
    for i in md.disasm(bytes(I.mem[p:p+4]),p): ins[p]=i
TB=('_gliExecDispatchTable','_gleNewList','_gliCompDispatchTable','_gliInitDispatchTable','_gliCompExecDispatchTable')
res=[];miss=[]
for l in open(sys.argv[1]):
    r=l.rstrip('\n').split('\t')
    if r[5]=='-' or r[1] not in TB: continue
    p=int(r[0],16); reg=r[6]; D=None; q=p+4
    for _ in range(20):
        i=ins.get(q)
        if not i: break
        if i.mnemonic=='stw' and i.op_str.startswith(reg+','):
            m=re.match(r'r\d+, (-?\w+)\((r\d+)\)',i.op_str); D=(int(m.group(1),0),m.group(2)); break
        if i.mnemonic=='b' and not i.op_str.startswith('0x'): break
        if i.mnemonic=='b': q=int(i.op_str,0); continue
        if i.mnemonic=='blr': break
        q+=4
    if D: res.append((r[1],r[5],D[0],D[1],r[0]))
    else: miss.append(r)
with open(sys.argv[2],'w') as f:
    for x in res: f.write('\t'.join(map(str,x))+'\n')
print(len(res),'slots',len(miss),'missing',[m[5] for m in miss])
