export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
ulimit -u 280
U=$HOME/rung3; C=$U/proof_h/cov; Z=$U/gleng_fz; O=$U/gld6/scan326; mkdir -p $O
ST=$Z/GLEngine_stockcopy
[ "$(md5 -q $C/fnfuzz_cov)" = 2c4b2106c50718079fe2c91e2dec3631 ] || { echo wrong-bin > $O/INVALID; exit 1; }
cp $ST $O/stockcopy
echo "$(date "+%b %d %H:%M:%S") pid=$$ j326 STACKFILL exposure scan, older plain27 credit ledger (proof_h/gl/plain27.tsv, 2654 rows; env as run_glcov.sh LISTCTX/LISTUNINF/FLOATARGS/ALARM): stock-vs-stockcopy (stock address both sides), STACKFILL=0 vs 5a5a5a5a, 60 trials (credit used 12; first 12 are the same seeds), two row halves, plain no COVBLOCKS (fork H)" >> $U/inflight.txt
P=$O/p27; mkdir -p $P; cp $U/proof_h/gl/plain27.tsv $P/plain27.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3; print; next} /^#/{print;next}{$4=$3; print}' $P/plain27.tsv > $P/same.tsv
awk -F'\t' '/^#anchor/{if($3!=$4)bad=1;next} /^#/{next}{if($3!=$4)bad=1} END{exit bad}' $P/same.tsv || { echo same-addr-assert-failed > $P/INVALID; exit 1; }
export FNFUZZ_LISTCTX=1 FNFUZZ_LISTUNINF=1 FNFUZZ_FLOATARGS=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG_EVERY=20 FNFUZZ_LISTDIFFS=2
for h in a b; do if [ $h = a ]; then R=@0,1327; else R=@1327,1327; fi
  for f in 0 5; do if [ $f = 0 ]; then FF=0; else FF=5a5a5a5a; fi
    env FNFUZZ_STACKFILL=$FF $U/fnf_F/legrun.sh $P/F${f}$h.legs $C/fnfuzz_cov $P/same.tsv $ST $O/stockcopy 60 $R > $P/F${f}$h.out 2> $P/F${f}$h.err; echo $? > $P/F${f}$h.rc
  done
done
echo "$(date "+%b %d %H:%M:%S") j326 done" >> $U/inflight.txt
touch $O/DONE
