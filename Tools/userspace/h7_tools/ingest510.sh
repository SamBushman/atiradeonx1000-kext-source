#!/bin/bash
# ingest510.sh : ingest j510 (Loop* dtor rows at G true entries), one run per stub value, credit rows only
cd $HOME/g5logs/proof_ledger/h7
W=$HOME/g5logs/proof_ledger/wt/Userspace/proof_inputs
EXC="LoopIndexedConstSet__deleting_dtor LoopIndexedInputSet__deleting_dtor LoopIndexedOutputSet__deleting_dtor LoopRegister__dtor LoopRegister__deleting_dtor LoopIndexedSet__dtor LoopIndexedSet__deleting_dtor LoopHeader__deleting_dtor LoopFooter__deleting_dtor"
for V in 0 1 0x50001000 0x50004f40; do
  S=x510/gld_dtor_true/s$V; T=gld_h7_f510_dtor_s${V#0x}
  [ "$V" = 0 ] && T=gld_h7_f510_dtor_s0; [ "$V" = 1 ] && T=gld_h7_f510_dtor_s1
  cp x510/gld_dtor_true/image_md5.txt $S/image_md5.txt; md5sum x510/gld_dtor_true/stockcopy | cut -d' ' -f1 > $S/stock_md5.txt
  python3 gle_eval.py $S $S/ledger.tsv x510/gld_dtor_true/blocks.tsv 100 > $S/eval.tsv 2>$S/eval.err
  for n in $EXC; do sed -i "s/^\($n\t.*\t\)PASS\t/\1EXCL\t/" $S/eval.tsv; done
  python3 pack_fam.py $T $S $S/ledger.tsv $S/eval.tsv "fork H Dec 29 j510 (a) + j513 (b repeat, byte-identical): GLDriver head 20782dd9 Loop* dtor rows at G true entries (dtor_true_entries.tsv md5 352a2a15, commit 4b60295e8), spec gld_dtor_v1 a5ee7661, stub ea270->fd6a0 value $V, 100 trials, typed i, head(fnfuzz_cov)+same-copy+rot (ring partner), blocks true-extent hit==total; Register/IndexedSet rows (order-only pairing) and all deleting dtors (this==NULL edge never exercised, G gld59_edge_unexercised.tsv) NOT credited" 100 GLDriver
  python3 - $T $S <<'PY'
import sys,os
T,S=sys.argv[1:3]
W=os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/proof_inputs')
E=[l.split('\t') for l in open(S+'/eval.tsv') if not l.startswith('#')]
P={e[0] for e in E if e[9].strip()=='PASS'}
f=W+'/runs/%s/%s_ledger.tsv'%(T,T)
o=[l for l in open(f).read().split('\n') if l.startswith('#') or (len(l.split('\t'))>1 and l.split('\t')[1] in P)]
open(f,'w').write('\n'.join(o)+'\n')
q=open('runs_line_%s.tsv'%T).read().rstrip('\n').split('\t'); q[6]=str(len(P)); q[11]='0:%d'%len(P)
open(W+'/runs.tsv','a').write('\t'.join(q)+'\n')
open(W+'/run_heads.tsv','a').write('%s\t20782dd9f79c8d4312cc3d0e5a267a35\n'%T)
open(W+'/legs_proven.tsv','a').write('%s\tj510 job script (gld6/jobs/j510_dtor_true.sh, fork H Dec 29) runs head (fnfuzz_cov), same-copy and rot in one loop; env per leg differs only in FNFUZZ_COVBLOCKS/COVOUT and the stub/same image arguments; no .legs files; inflight lines "j510_dtor_true stub=V head/same/rot start" pid 10152; rc 0 0 0\n'%T)
print(T,'PASS',len(P),sorted(P))
PY
  D=$W/evidence/run_specs/$T; mkdir -p $D; cp $S/head.rc $S/same.rc $S/rot.rc $S/image_md5.txt $D/; (cd $D; md5sum * | grep -v MD5SUMS > MD5SUMS); python3 pack_index.py $T GLDriver
done
