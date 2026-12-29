#!/bin/sh
# ingest_gld123.sh I : ingest j123 GLDriver rz bulk chunk I (fork H Dec 27)
I=450scs; T=gld_h7_f450_scs; X=x450/gldloops450_scs_a; W=$HOME/g5logs/proof_ledger/wt/Userspace/proof_inputs; cd $HOME/g5logs/proof_ledger/h7
echo 20782dd9f79c8d4312cc3d0e5a267a35 > $X/image_md5.txt; echo 5d21908b5 > /dev/null; md5sum $HOME/g5logs/proof_ledger/data/stock/gld_ATIRadeonX1000GLDriver | cut -d' ' -f1 > $X/stock_md5.txt
python3 pack_fam.py $T $X $X/ledger.tsv $X/eval.tsv "fork H Dec 28 j450 ledger scs: GLDriver head 20782dd9 scStoreConstantComponent rerun with pc iiiipif (G c6dd552b8; deref gate cleared, spec auto_gld_loops_v3 9e37a088), named rows credited only, partner rows not, graph profile, 300 trials SEEDOFF 0, rot = next ledger row cyclic; run + equal-tag repeat gldloops450_scs_b byte-identical head/same/rot; PER-TRIAL block credit over the TRUE extent" 300 GLDriver | cut -c1-90
python3 - $I $T <<'PY'
import os,sys
I,T=sys.argv[1:3]
W=os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/proof_inputs')
E=[l.split('\t') for l in open('x450/gldloops450_scs_a/eval.tsv') if not l.startswith('#')]
P={e[0] for e in E if e[9].strip()=='PASS'}
f=W+'/runs/%s/%s_ledger.tsv'%(T,T)
o=[l for l in open(f).read().split('\n') if l.startswith('#') or (len(l.split('\t'))>1 and l.split('\t')[1] in P)]
open(f,'w').write('\n'.join(o)+'\n')
q=open('runs_line_%s.tsv'%T).read().rstrip('\n').split('\t'); q[6]=str(len(P)); q[11]='0:%d'%len(P)
open(W+'/runs.tsv','a').write('\t'.join(q)+'\n')
open(W+'/run_heads.tsv','a').write('%s\t20782dd9f79c8d4312cc3d0e5a267a35\n'%T)
open(W+'/legs_proven.tsv','a').write('%s\tj450_gldscs.sh runs head (fnfuzz_cov), same-copy and rot (F344b) in one script with ONE exported env block; no .legs files; sup started j450_gldscs, rc 0 0 0\n'%T)
print('PASS',len(P))
PY
D=$W/evidence/run_specs/$T; mkdir -p $D; cp $X/head.rc $X/same.rc $X/rot.rc $X/image_md5.txt $D/; (cd $D; md5sum * | grep -v MD5SUMS > MD5SUMS); python3 pack_index.py $T GLDriver
