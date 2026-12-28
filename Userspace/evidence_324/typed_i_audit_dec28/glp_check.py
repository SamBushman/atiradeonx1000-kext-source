#!/usr/bin/env python3
# for every glp run since Dec 27: match each repo outs/<row>.<t>.real.out by md5 to the G5 dir that produced it, read that dir's per-row listing type, compare with the ingested ledger type.
import os,glob,hashlib,collections
PI=os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/proof_inputs')
idx=collections.defaultdict(list)
for l in open('typeidx_all.tsv'):
    h,d,pre,nm,ty=l.rstrip('\n').split('\t'); idx[h].append((d,pre,nm,ty))
def types(p):
    d={}
    for l in open(p,errors='replace'):
        if l.startswith('#') or not l.strip(): continue
        q=l.rstrip('\n').split('\t')
        if len(q)>=7: d[q[1]]=q[6]
    return d
rows=[];runs=[]
for rd in sorted(glob.glob(PI+'/runs/glp_h7_*')):
    name=os.path.basename(rd); L=types(rd+'/'+name+'_ledger.tsv')
    nok=nbad=nun=0
    for row,t in L.items():
        fs=glob.glob(rd+'/outs/'+row+'.*.real.out')
        if not fs: nun+=1; rows.append((name,row,t,'NO-RAW-REAL-OUT','',''));continue
        h=hashlib.md5(open(fs[0],'rb').read()).hexdigest()
        m=idx.get(h)
        if not m: nun+=1; rows.append((name,row,t,'NO-G5-MATCH','',''));continue
        tys={x[3] for x in m}; dirs=','.join(x[0] for x in m)
        if tys=={t}: nok+=1
        else: nbad+=1; rows.append((name,row,t,'MISMATCH' if len(tys)==1 else 'AMBIG',','.join(sorted(tys)),dirs))
    runs.append((name,len(L),nok,nbad,nun))
with open('glp_check_rows.tsv','w') as f:
    f.write('run\trow\tledger_type\tstatus\tactual_type\tg5_dir\n')
    for r in rows: f.write('\t'.join(r)+'\n')
for r in runs: print(*r)
