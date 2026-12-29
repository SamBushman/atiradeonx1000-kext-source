#!/usr/bin/env python3
# distinct_audit.py : over all GLEngine runs with head.out.txt (+rot.out.txt) list (run,row) whose LINE-based gates pass but whose DISTINCT-trial gates fail (coordinator ruling Dec 28). fork H
import os,sys,csv
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import distinct_eval as D
PI=os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/proof_inputs/')
runs=[l.split('\t') for l in open(PI+'runs.tsv') if not l.startswith('#')]
state={}
for l in open(os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv')):
    q=l.split('\t')
    if q[0]=='GLEngine': state[q[1]]=q[5]
corp=sys.argv[1] if len(sys.argv)>1 else 'GLEngine'
res=[]
for q in runs:
    if len(q)<2 or q[1]!=corp: continue
    rid=q[0]; d=PI+'runs/'+rid+'/'
    h=d+'head.out.txt'; r=d+'rot.out.txt'
    if not os.path.exists(h): continue
    o=D.per_row(h,r if os.path.exists(r) else None)
    haverot=os.path.exists(r)
    for n,v in o.items():
        okl=v['stock0_l']>=20 and v['trials_l']>=50 and (v['rotboth_l']>=20 if haverot else True)
        okd=v['stock0_d']>=20 and v['trials_d']>=50 and (v['rotboth_d']>=20 if haverot else True)
        if okl and not okd: res.append((rid,n,v,haverot,state.get(n,'-')))
w=open(sys.argv[2] if len(sys.argv)>2 else '/dev/stdout','w')
w.write('#run\trow\tcurrent_state\ttrials(lines/distinct)\tstock0(lines/distinct)\trotboth(lines/distinct)\thave_rot\n')
for rid,n,v,hr,st in sorted(res,key=lambda x:(x[1],x[0])):
    w.write('%s\t%s\t%s\t%d/%d\t%d/%d\t%d/%d\t%s\n'%(rid,n,st,v['trials_l'],v['trials_d'],v['stock0_l'],v['stock0_d'],v['rotboth_l'],v['rotboth_d'],'y' if hr else 'n'))
print(len(res),'run-rows flagged',file=sys.stderr)
