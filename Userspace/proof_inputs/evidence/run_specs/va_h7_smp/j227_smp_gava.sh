export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
ulimit -u 280
cd $HOME/rung3/fnf_F || exit 1; U=$HOME/rung3; D=$U/fnf_F/h7; P=$U/proof_h
echo "$(date "+%b %d %H:%M:%S") pid=$$ j227 RETURN-UNVERIFIED sample (seed 20261227200500) GA 7 + VA 10 rows typed ret i, fnfuzz_cov head (true-extent blocks) + same-copy + rot cyclic, 150 trials, SEEDOFF 7600 (fork H)" >> $U/inflight.txt
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_SEEDOFF=7600
for c in ga va; do
  if [ $c = ga ]; then IMG=$U/us_f7ee837fall/ga/ATIRadeonX1000GA; ST=/Library/ATIRadeonX1000-Rebuilt/stock/ga_ATIRadeonX1000GA; M=GA; else IMG=$U/us_f7ee837fall/va/ATIRadeonX1000VADriver; ST=/Library/ATIRadeonX1000-Rebuilt/stock/va_ATIRadeonX1000VADriver; M=VA; fi
  export IMG; O=$D/smp_$c; mkdir -p $O
  python3 $U/fnf_F/retchk.py $D/smp/$c.tsv $M --fix $O/led.tsv || continue
  sh $U/fnf_F/retchk.sh $O/led.tsv $M || continue
  cp $D/smp/${c}_b.tsv $O/blocks.tsv; cp $ST $O/stockcopy
  awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3; print; next} /^#/{print;next} {$4=$3; print}' $O/led.tsv > $O/same.tsv
  awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next} {k++; r[k]=$0; a[k]=$4} END{for(i=1;i<=k;i++){n=split(r[i],f,"\t"); f[4]=a[(i%k)+1]; s=f[1]; for(c=2;c<=n;c++) s=s"\t"f[c]; print s}}' $O/led.tsv > $O/rot.tsv
  FNFUZZ_COVBLOCKS=$O/blocks.tsv FNFUZZ_COVOUT=$O/covout.txt $P/cov/fnfuzz_cov $O/led.tsv $ST $IMG 150 > $O/head.out 2> $O/head.err; echo $? > $O/head.rc
  env FNFUZZ_LISTDIFFS=1 $U/fnf_F/fnfuzz_F344b $O/same.tsv $ST $O/stockcopy 150 > $O/same.out 2> $O/same.err; echo $? > $O/same.rc
  env FNFUZZ_LISTDIFFS=1 $U/fnf_F/fnfuzz_F344b $O/rot.tsv $ST $IMG 150 > $O/rot.out 2> $O/rot.err; echo $? > $O/rot.rc
  touch $O/DONE
done
echo "$(date "+%b %d %H:%M:%S") j227 done" >> $U/inflight.txt
