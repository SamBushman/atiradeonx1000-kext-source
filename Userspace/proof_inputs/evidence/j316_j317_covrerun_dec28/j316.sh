export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
ulimit -u 280
U=$HOME/rung3; GP=$U/gleng_pt; C=$U/proof_h/cov; Z=$U/gleng_fz; O=$U/gld6/covrerun316; mkdir -p $O
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt; ST=$Z/GLEngine_stockcopy
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image > $O/INVALID; exit 1; }
[ "$(md5 -q $C/fnfuzz_cov)" = 2c4b2106c50718079fe2c91e2dec3631 ] || { echo wrong-bin > $O/INVALID; exit 1; }
cp $ST $O/stockcopy
echo "$(date "+%b %d %H:%M:%S") pid=$$ j316 COVBLOCKS same-binary rerun (coordinator Dec 28 ruling): per source dir, the head-leg env of the original, rows restricted to the demoted rows, SAME binary fnfuzz_cov 2c4b2106 for 4 legs: A head+COVBLOCKS, B head plain, C stock-vs-stockcopy +COVBLOCKS, D stock-vs-stockcopy plain; same seeds (fork H)" >> $U/inflight.txt
# one: TAG SRCDIR TRIALS ROW1[,ROW2...]
one() {
  T=$1; D=$GP/$2; N=$3; ROWS=$4; P=$O/$T; mkdir -p $P
  CB=$(grep '^FNFUZZ_COVBLOCKS=' $D/head.legs | cut -d= -f2-)
  awk -F'\t' -v rows=",$ROWS," '/^#/{print;next} index(rows, ","$2",")>0{print}' $D/ledger.tsv > $P/ledger.tsv
  cut -f1 $P/ledger.tsv | grep -v '^#' > $P/ids.txt
  awk -F'\t' 'NR==FNR{a[$1]=1;next} ($1 in a)' $P/ids.txt $CB > $P/blocks.tsv
  awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next}{$4=$3; print}' $P/ledger.tsv > $P/same.tsv
  grep '^FNFUZZ_' $D/head.legs | grep -v -E '^FNFUZZ_(COVBLOCKS|COVOUT)=' | sed 's/^/export /' > $P/env.sh
  echo "rows=$ROWS trials=$N src=$D blocks=$(wc -l < $P/blocks.tsv)" > $P/info.txt
  . $P/env.sh
  FNFUZZ_COVBLOCKS=$P/blocks.tsv FNFUZZ_COVOUT=$P/A.cov $U/fnf_F/legrun.sh $P/A.legs $C/fnfuzz_cov $P/ledger.tsv $ST $I $N > $P/A.out 2> $P/A.err; echo $? > $P/A.rc
  $U/fnf_F/legrun.sh $P/B.legs $C/fnfuzz_cov $P/ledger.tsv $ST $I $N > $P/B.out 2> $P/B.err; echo $? > $P/B.rc
  FNFUZZ_COVBLOCKS=$P/blocks.tsv FNFUZZ_COVOUT=$P/C.cov $U/fnf_F/legrun.sh $P/C.legs $C/fnfuzz_cov $P/same.tsv $ST $O/stockcopy $N > $P/C.out 2> $P/C.err; echo $? > $P/C.rc
  $U/fnf_F/legrun.sh $P/D.legs $C/fnfuzz_cov $P/same.tsv $ST $O/stockcopy $N > $P/D.out 2> $P/D.err; echo $? > $P/D.rc
  touch $P/DONE
}
one avm h7_rr2_gle00 100 _gleAllocVertexMachine
one fqs h7_rr2_gle04 100 _gleFeedbackQuadStrip
one cl h7_f161_00 100 _glCallList_ListExec
one ed h7_c303_e00 300 _glEnable_ListExec,_glDisable_ListExec
one cfs h7_c301_e00 300 _glCheckFramebufferStatusEXT_Exec
echo "$(date "+%b %d %H:%M:%S") j316 done" >> $U/inflight.txt
touch $O/DONE
