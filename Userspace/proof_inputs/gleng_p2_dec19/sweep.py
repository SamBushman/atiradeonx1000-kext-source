#!/usr/bin/env python3
"""sweep.py TEMPLATE ENTRY LEADERFILE name=v1,v2 ... : cross product emulator sweep, prints for each variable value the leaders it first adds, and the unhit leaders. (fork F Dec 19)"""
import os,sys,itertools,time
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import emu_cov as E
tpl=open(sys.argv[1]).read(); entry=int(sys.argv[2],16)
L=[int(x,16) for x in open(sys.argv[3]).read().split(',')]; Ls=set(L)
vs=[a.split('=',1) for a in sys.argv[4:]]; names=[v[0] for v in vs]; vals=[v[1].split(',') for v in vs]
hit={}; t0=time.time(); n=0; errs={}
for tup in itertools.product(*vals):
    t=tpl
    for nm,v in zip(names,tup): t=t.replace('{%s}'%nm,v)
    r,ret,cov=E.run(t,entry,'sw'); n+=1
    if r.startswith('SELF-UNSUPPORTED'): print(r); sys.exit(1)
    if ret and ret[0]!='True': errs[ret[1]]=errs.get(ret[1],0)+1
    for a in cov & Ls: hit.setdefault(a,dict(zip(names,tup)))
print('runs',n,'secs',int(time.time()-t0),'leaders hit',len(hit),'/',len(L),'non-returning',errs)
print('UNHIT',' '.join('%x'%a for a in L if a not in hit))
by={}
for a,c in hit.items(): by.setdefault(tuple(sorted(c.items())),[]).append(a)
for c,ls in sorted(by.items(),key=lambda x:-len(x[1]))[:40]: print(dict(c),len(ls))
