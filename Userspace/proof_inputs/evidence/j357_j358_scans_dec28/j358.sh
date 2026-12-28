export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
ulimit -u 280
U=$HOME/rung3; D=$U/fnf_F/h7; P=$U/proof_h; C=$P/cov; O=$U/gld6/scan358; mkdir -p $O
[ "$(md5 -q $C/fnfuzz_cov)" = 2c4b2106c50718079fe2c91e2dec3631 ] || { echo wrong-bin > $O/INVALID; exit 1; }
echo "$(date "+%b %d %H:%M:%S") pid=$$ j358 STACKFILL exposure scan GA (7 rows) + VA (10 rows) sample ledgers (j227 launch listings smp_ga/smp_va led.tsv, j227 env/SEEDOFF 7600): stock-vs-stockcopy, STACKFILL=0 vs 5a5a5a5a, 150 trials (fork H, recipe j320)" >> $U/inflight.txt
for c in ga va; do
  if [ $c = ga ]; then ST=/Library/ATIRadeonX1000-Rebuilt/stock/ga_ATIRadeonX1000GA; else ST=/Library/ATIRadeonX1000-Rebuilt/stock/va_ATIRadeonX1000VADriver; fi
  Q=$O/$c; mkdir -p $Q; cp $ST $Q/stockcopy; cp $D/smp_$c/led.tsv $Q/ledger.tsv
  awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3; print; next} /^#/{print;next}{$4=$3; print}' $Q/ledger.tsv > $Q/same.tsv
  awk -F'\t' '/^#anchor/{if($3!=$4)bad=1;next} /^#/{next}{if($3!=$4)bad=1} END{exit bad}' $Q/same.tsv || { echo same-addr-assert-failed > $Q/INVALID; continue; }
  for f in 0 5; do if [ $f = 0 ]; then FF="FNFUZZ_STACKFILL=0"; else FF="FNFUZZ_STACKFILL=5a5a5a5a"; fi
    env $FF FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_SEEDOFF=7600 $U/fnf_F/legrun.sh $Q/F$f.legs $C/fnfuzz_cov $Q/same.tsv $ST $Q/stockcopy 150 > $Q/F$f.out 2> $Q/F$f.err; echo $? > $Q/F$f.rc
  done
  touch $Q/DONE
done
echo "$(date "+%b %d %H:%M:%S") j358 done" >> $U/inflight.txt
touch $O/DONE
