#!/usr/bin/env python3
"""typed_audit.py: for every run in proof_inputs/runs.tsv, compare the return type column (col 7) of the run's ingested <run>_ledger.tsv with the type the run actually executed with.
actual listing = (glp runs) outs/<row>.real.tsv (the per-row listing solver_run writes at run time), else the launch-time copy ledger.tsv in the proof-ledger h7/ job dir whose head.out has the same md5 as runs/<run>/head.out.txt.
No exception swallowing: a run with neither source is reported UNVERIFIABLE (never silently OK)."""
import os,sys,glob,hashlib,csv,subprocess
PL=os.path.expanduser('~/g5logs/proof_ledger'); PI=PL+'/wt/Userspace/proof_inputs'
def types(path):
    d={}
    for l in open(path,errors='replace'):
        if l.startswith('#') or not l.strip(): continue
        p=l.rstrip('\n').split('\t')
        if len(p)>=7: d[p[1]]=p[6]
    return d
def md5(p): return hashlib.md5(open(p,'rb').read()).hexdigest()
idx={}
for d in glob.glob(PL+'/h7/*/head.out'):
    idx.setdefault(md5(d),[]).append(os.path.dirname(d))
runs=[l.split('\t') for l in open(PI+'/runs.tsv') if not l.startswith('#')]
out=[]; summ=[]
for r in runs:
    name,corp=r[0],r[1]; rd=PI+'/runs/'+name
    lg=rd+'/'+name+'_ledger.tsv'
    if not os.path.exists(lg): summ.append((name,corp,'NO-LEDGER','','','')); continue
    L=types(lg)
    try:
        dt=subprocess.check_output(['git','-C',PL+'/wt','log','--diff-filter=A','--format=%ad','--date=short','--',rd],text=True).strip().split('\n')[-1]
    except Exception as e: raise
    src=None; A={}
    if os.path.isdir(rd+'/outs') and glob.glob(rd+'/outs/*.real.tsv'):
        src='outs/*.real.tsv'
        for f in glob.glob(rd+'/outs/*.real.tsv'): A.update(types(f))
    else:
        ho=rd+'/head.out.txt'
        if os.path.exists(ho) and md5(ho) in idx:
            ds=[d for d in idx[md5(ho)] if os.path.exists(d+'/ledger.tsv')]
            cands=[types(d+'/ledger.tsv') for d in ds]
            if ds:
                src='h7/'+'+'.join(os.path.basename(x) for x in ds)
                full=[c for c in cands if all(c.get(k)==v for k,v in L.items())]
                if len(ds)>1 and full and len(full)<len(ds): src+=' AMBIGUOUS(identical head.out, listings differ; one matches the ingested ledger)'
                A=full[0] if full else cands[0]
    if src is None: summ.append((name,corp,'UNVERIFIABLE',dt,len(L),'')); continue
    bad=0; miss=0
    for row,t in L.items():
        if row not in A: miss+=1; out.append((name,corp,dt,row,t,'ABSENT-FROM-ACTUAL',src)); continue
        if A[row]!=t: bad+=1; out.append((name,corp,dt,row,t,A[row],src))
    summ.append((name,corp,'OK' if not bad and not miss else 'MISMATCH',dt,len(L),'bad=%d absent=%d src=%s'%(bad,miss,src)))
with open('typed_audit_rows.tsv','w') as f:
    f.write('run\tcorpus\tadded\trow\tledger_type\tactual_type\tsource\n')
    for o in out: f.write('\t'.join(map(str,o))+'\n')
with open('typed_audit_runs.tsv','w') as f:
    f.write('run\tcorpus\tstatus\tadded\trows\tdetail\n')
    for s in summ: f.write('\t'.join(map(str,s))+'\n')
import collections
print(collections.Counter(s[2] for s in summ)); print(len(out),'mismatching rows')
