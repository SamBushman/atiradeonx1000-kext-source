#!/usr/bin/env python3
"""G Dec 28: compare the STOP1 stack dumps of two fills over the address range LO..HI (hex). usage: memdiff.py p1_a.out p1_b.out LO HI"""
import sys,re
def load(f):
    t=open(f,errors='replace').read(); t=t[t.index('==STOP1=='):]; mem={}
    for m in re.finditer(r'^(0x[0-9a-f]+)[^:\n]*:\s+((?:0x[0-9a-f]{8}\s*)+)$',t,re.M):
        b=int(m.group(1),16)
        for i,x in enumerate(m.group(2).split()): mem[b+4*i]=int(x,16)
    return mem
a,b=load(sys.argv[1]),load(sys.argv[2]); lo,hi=int(sys.argv[3],16),int(sys.argv[4],16)
for ad in range(lo,hi,4):
    if ad in a and ad in b and a[ad]!=b[ad]: print('%x  fill0 %08x  fill5a %08x'%(ad,a[ad],b[ad]))
