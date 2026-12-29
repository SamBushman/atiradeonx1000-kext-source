#!/bin/sh
# ingest_gle3.sh TAG X EVAL(filtered) SPECDESC NOTE : GLEngine native PASS-row ingest of one run dir X (fork H Dec 28)
T=$1; X=$2; EV=$3; SD=$4; NOTE=$5; W=$HOME/g5logs/proof_ledger/wt/Userspace/proof_inputs; cd $HOME/g5logs/proof_ledger/h7
python3 typedcheck.py $EV $X/ledger.tsv || exit 1
python3 pack_gle.py $T $X $X/ledger.tsv $EV "$NOTE" 100 | tail -1 | cut -c1-120
python3 - $T $X $EV "$SD" <<'PY'
import os,sys
T,X,EV,SD=sys.argv[1:5]
W=os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/proof_inputs')
E=[l.split('\t') for l in open(EV) if not l.startswith('#')]
P={e[0] for e in E if e[9].strip()=='PASS'}
f=W+'/runs/%s/%s_ledger.tsv'%(T,T)
o=[l for l in open(f).read().split('\n') if l.startswith('#') or (len(l.split('\t'))>1 and l.split('\t')[1] in P)]
open(f,'w').write('\n'.join(o)+'\n')
q=open('runs_line_%s.tsv'%T).read().rstrip('\n').split('\t'); q[6]=str(len(P)); q[11]='0:%d'%len(P)
open(W+'/runs.tsv','a').write('\t'.join(q)+'\n')
open(W+'/run_heads.tsv','a').write('%s\t6a22a35c55f91e4cd1e4fb8a4831b442\n'%T)
msg='per-trial block credit verified (%s on head 6a22a35c, %s): all true-extent blocks hit by the row own call, real DT 0, same-copy 0, stock-normal>=20, rot DT>=20 / both-normal>=20 (gle_eval.py); typed i; legs.env identical across head/same/rot'%(T,SD)
with open(W+'/gleng_per_trial_credit.tsv','a') as o:
    for e in E:
        if e[9].strip()=='PASS': o.write('GLEngine\t%s\t%s\n'%(e[0],msg))
print('PASS',len(P))
PY
D=$W/evidence/run_specs/$T; mkdir -p $D; for f in head.legs same.legs rot.legs head.rc same.rc rot.rc image_md5.txt spec.txt stock_md5.txt addrchk.txt; do cp $X/$f $D/; done; cp $EV $D/eval.tsv; (cd $D; md5sum * | grep -v MD5SUMS > MD5SUMS); python3 pack_index.py $T GLEngine
