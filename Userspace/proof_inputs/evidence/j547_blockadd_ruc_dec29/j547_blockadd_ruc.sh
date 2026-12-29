export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
ulimit -u 280
# j547 (fork H, Dec 29): _BlockAddSuccessor RUC pair (G blockadd_ruc_dec29, 761feb91f): typed-i (ledger 7db41090) and typed-v numeric-only (ledger 2a23a9ab) a/b, head+same+rot, 300 trials, spec_blockadd_g1 97c64a1a, blocks bb506de8; head = sbs 17b6fbb0 (= head of record 076704cf except LC_ID_DYLIB, H byte compare); head address ad290 (not a9470)
U=$HOME/rung3; F=$U/fnf_F; H=$F/h7; I=$H/blockadd547
HD=$U/us_f7e3be71/sbs/libGLProgrammability.dylib; ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; SC=$F/d_ctl/stock_copy.dylib; B=$U/g181_g1/fnfuzz_stubfn_cov17; SP=$I/spec_blockadd_g1.spec
[ "$(md5 -q $HD)" = 17b6fbb0583d1ae108e00a0e9f4421c4 ] || { echo wrong-head; exit 1; }
[ "$(md5 -q $ST)" = 7f9f4e4e29e7ec66dac4748872863b4b ] || { echo wrong-stock; exit 1; }
[ "$(md5 -q $SC)" = 7f9f4e4e29e7ec66dac4748872863b4b ] || { echo wrong-stockcopy; exit 1; }
[ "$(md5 -q $B)" = c6c4a6f9c687102ae0343ac3ede88107 ] || { echo wrong-binary; exit 1; }
[ "$(md5 -q $I/ledger_succ_i.tsv)" = 7db41090ed3870e3df2222f208545a36 ] && [ "$(md5 -q $I/ledger_succ_v.tsv)" = 2a23a9ab0dd9dc29561d806d145bdd7d ] && [ "$(md5 -q $I/blocks_succ.tsv)" = bb506de8b9fa4a3379204a493c4fdd9a ] && [ "$(md5 -q $SP)" = 97c64a1a7868aa84c7e35d8f6f5599a2 ] || { echo wrong-input; exit 1; }
export IMG=$HD
cd $F || exit 1
for V in i v; do
for R in a b; do
O=$H/glp_blockadd_${V}_$R; mkdir -p $O
cp $I/ledger_succ_$V.tsv $O/led.tsv; cp $I/blocks_succ.tsv $O/blocks.tsv; cp $SP $O/spec.txt; md5 -q $HD > $O/image_md5.txt; md5 -q $ST > $O/stock_md5.txt; md5 -q $B > $O/binary_md5.txt
if [ $V = i ]; then sh $F/retchk.sh $O/led.tsv libGLProgrammability > $O/retchk.out 2>&1; tail -3 $O/retchk.out >> $U/inflight.txt; else echo "typed-v numeric-only run: retchk refuses typed v for _BlockAddSuccessor (ret_need i); run as RUC numeric-only per coordinator" > $O/retchk.out; fi
awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3;print;next} /^#/{print;next}{$4=$3;print}' $O/led.tsv > $O/same.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next} {k++; r[k]=$0; a[k]=$4} END{for(i=1;i<=k;i++){n=split(r[i],f,"\t"); f[4]=a[(i%k)+1]; s=f[1]; for(c=2;c<=n;c++) s=s"\t"f[c]; print s}}' $O/led.tsv > $O/rot.tsv
for L in head same rot; do
  case $L in head) T=$O/led.tsv; IM=$HD; CB="FNFUZZ_COVBLOCKS=$O/blocks.tsv FNFUZZ_COVOUT=$O/covout.txt";; same) T=$O/same.tsv; IM=$SC; CB="FNFUZZ_X=1";; rot) T=$O/rot.tsv; IM=$HD; CB="FNFUZZ_X=1";; esac
  echo "$(date "+%b %d %H:%M:%S") pid=$$ j547_blockadd_ruc $V $R $L start" >> $U/inflight.txt
  env $CB FNFUZZ_GRAPHSPEC=$SP FNFUZZ_PROFILE=graph FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=5000000 FNFUZZ_ARENA_KB=512 $F/legrun.sh $O/$L.legs $B $T $ST $IM 300 > $O/$L.out 2> $O/$L.err; echo $? > $O/$L.rc
done
touch $O/DONE
done
done
echo "$(date "+%b %d %H:%M:%S") j547_blockadd_ruc done" >> $U/inflight.txt
