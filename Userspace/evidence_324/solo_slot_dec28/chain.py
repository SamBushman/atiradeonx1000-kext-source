#!/usr/bin/env python3
"""G Dec 28: walk the PPC Darwin back-chain in a gdb STOP1 stack dump. usage: chain.py p1.out [marker=STOP1]
prints frame sp, saved LR (at sp_prev+8 of the CALLER chain: LR save word of a frame is at *(back-chain)+8)."""
import sys,re
t=open(sys.argv[1],errors='replace').read(); t=t[t.index('==STOP1=='):]
mem={}
for m in re.finditer(r'^(0x[0-9a-f]+)[^:\n]*:\s+((?:0x[0-9a-f]{8}\s*)+)$',t,re.M):
    b=int(m.group(1),16)
    for i,x in enumerate(m.group(2).split()): mem[b+4*i]=int(x,16)
r1=int(re.search(r'^r1\s+(0x[0-9a-f]+)',t,re.M).group(1),16); lr=int(re.search(r'^lr\s+(0x[0-9a-f]+)',t,re.M).group(1),16)
print('r1',hex(r1),'lr',hex(lr),'dump range',hex(min(mem)),hex(max(mem)))
sp=r1
for k in range(40):
    if sp not in mem: print('frame',k,'sp',hex(sp),'outside dump'); break
    bc=mem[sp]; sv=mem.get(bc+8)
    print('frame',k,'sp',hex(sp),'back-chain',hex(bc),'caller-lr(saved in caller frame+8)',hex(sv) if sv is not None else None)
    if bc<=sp: break
    sp=bc
