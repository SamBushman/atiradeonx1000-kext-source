#!/usr/bin/env python3
"""cov.py SPECFILE STOCKADDR_HEX SIZE_HEX [EMU_CMD]: split the spec at its `func` blocks (header = everything before the first func, each func alternative run separately in the stock GLDriver emulator); prints per-alternative and union instruction coverage and the missed instruction addresses."""
import os,sys,re
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
if len(sys.argv)>4: os.environ['EMU_CMD']=sys.argv[4]
import emu_cov_gld as E
t=open(sys.argv[1]).read(); lo=int(sys.argv[2],16); n=int(sys.argv[3],16)
parts=re.split(r'(?m)^(?=func )',t); hdr=parts[0]; allc=set()
for k,p in enumerate(parts[1:]):
    r,ret,cov=E.run(hdr+p,lo,'c%d'%k); c=set(a for a in cov if lo<=a<lo+n); allc|=c
    print(k,r[:30],ret,len(c),len(allc))
print('union',len(allc),'of',n//4,'missed',' '.join('%x'%a for a in range(lo,lo+n,4) if a not in allc))
