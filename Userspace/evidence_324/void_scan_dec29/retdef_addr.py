#!/usr/bin/env python3
"""retdef_addr.py CORPUS ADDR SIZE [stock|head]: retdef.py exact r3/f1 definedness for an arbitrary function range (adds it to the image's function table)."""
import sys
sys.path.insert(0,'/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/void_scan_dec29')
import retdef_head as RH, retdef as R
c=sys.argv[1]; a=int(sys.argv[2],16); n=int(sys.argv[3]); side=sys.argv[4] if len(sys.argv)>4 else 'head'
if side=='stock':
    A=R.Analyzer.__mro__[1](c)   # retdef.Analyzer (stock table)
    R.STOCK[c]=R.STOCK[c]
else: A=RH.HA(c)
A.fns[a]=('arg',n); A.starts=sorted(A.fns)
rets,fl=A.summary(a)
print(c,'%x'%a,n,side,'r3',R.verdict(rets['r3']),sorted(rets['r3']),'f1',R.verdict(rets['f1']),sorted(rets['f1']),sorted(fl))
