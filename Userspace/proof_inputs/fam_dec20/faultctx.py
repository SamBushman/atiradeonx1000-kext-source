#!/usr/bin/env python3
"""faultctx.py PCOFF [N] : N instructions of stock GLDriver ending at PCOFF (the specdev first_stock_fault pc_off), to see which load produced the NULL base."""
import sys,os
sys.path.insert(0,os.path.expanduser('~/wt_perf_p2/Tools/userspace/emu')); import solve_reach as sr
img=sr.Image(os.path.expanduser(os.environ.get('IMG','~/g5logs/proof_ledger/ca/img/stock_gld_ATIRadeonX1000GLDriver')))
pc=int(sys.argv[1],16); n=int(sys.argv[2]) if len(sys.argv)>2 else 16
lo,hi=img.func_of(pc); ins=img.insns(lo,min(hi,pc+8))
print('func %x..%x'%(lo,hi))
for a in range(max(lo,pc-4*n),pc+8,4):
    i=ins.get(a)
    if i: print('%x %s %s%s'%(a,i.mnemonic,i.op_str,'   <== fault' if a==pc else ''))
