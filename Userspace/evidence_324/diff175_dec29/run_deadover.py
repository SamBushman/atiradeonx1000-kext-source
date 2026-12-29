#!/usr/bin/env python3
"""G Dec 29: run proof_smt_comp.py with a manual dead-argument override: callee -> arg regs proven (by hand, see README_rulings_dec29.md) never read. usage: run_deadover.py NAME=5-10,... -- <proof_smt_comp args>"""
import sys,os,runpy
sys.path.insert(0,'/home/sam/g5logs/proof_ledger/wt/Tools/userspace')
import proof_smt as S
i=sys.argv.index('--'); ov=sys.argv[1:i]; sys.argv=['proof_smt_comp.py']+sys.argv[i+1:]
for o in ov:
    n,r=o.split('='); a,b=r.split('-'); S.DEAD[n]=set(range(int(a),int(b)+1))
runpy.run_path('/home/sam/g5logs/proof_ledger/wt/Tools/userspace/proof_smt_comp.py',run_name='__main__')
