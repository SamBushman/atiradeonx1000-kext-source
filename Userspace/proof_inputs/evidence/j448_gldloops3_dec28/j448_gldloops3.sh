export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
. $HOME/rung3/fnf_F/h7/preflight_arena.inc; need_retneed
ulimit -u 280
U=$HOME/rung3; H=$U/fnf_F/h7; P=$U/proof_h; G=$H/gldloops3
HD=$U/gld_78b9ceda/gld_link/ATIRadeonX1000GLDriver_renamed; ST=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver
[ "$(md5 -q $HD)" = 20782dd9f79c8d4312cc3d0e5a267a35 ] || { echo wrong-image; exit 1; }
SP=$G/auto_gld_loops_v3.spec; [ "$(md5 -q $SP)" = 9e37a0882d27692520bda87749836e5a ] || { echo wrong-spec; exit 1; }
echo "$(date "+%b %d %H:%M:%S") pid=$$ j448 H GLDriver loop rows v3 (G 45ce5bfac gld_loops_dec28): ledgers cred(744404fc) D1(9bf3a9bb) D2(a285721f), spec 9e37a088; credit only scStoreConstantComponent SelectWord__isSplat Mask__countSetBits4 psnPackedLaneComponent psnPackedLaneSource gld_classifyTextureVariant (cred), psnPackedLaneNegate (D1), SelectWord__writtenLanesCoverRead (D2), head 20782dd9, graph profile, 300 trials, SEEDOFF=0, run + equal-tag repeat each, rot = next ledger row (cyclic); credit only the named row per ledger" >> $U/inflight.txt
for L in cred D1 D2; do for RUN in a b; do
(cd $U/fnf_F || exit 1
O=$H/gldloops448_${L}_$RUN; mkdir -p $O
cp $G/ledger_loops_$L.tsv $O/led0.tsv; cp $G/blocks_loops_$L.tsv $O/blocks.tsv; cp $SP $O/spec.used; md5 -q $SP > $O/spec.md5
python3 $U/fnf_F/retchk.py $O/led0.tsv GLDriver --fix $O/led.tsv > $O/retchk.out 2>&1 || { tail -2 $O/retchk.out >> $U/inflight.txt; exit 1; }
tail -2 $O/retchk.out >> $U/inflight.txt
export IMG=$HD FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_ARENA_KB=256 FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$SP FNFUZZ_SEEDOFF=0
cp $ST $O/stockcopy
awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3;print;next} /^#/{print;next}{$4=$3;print}' $O/led.tsv > $O/same.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next} {k++; row[k]=$0; id[k]=$4} END{for(i=1;i<=k;i++){m=split(row[i],f,"\t"); j=(i%k)+1; f[4]=id[j]; s=f[1]; for(c=2;c<=m;c++) s=s"\t"f[c]; print s}}' $O/led.tsv > $O/rot_rows.tsv
grep "^#" $O/led.tsv > $O/rot.tsv; cat $O/rot_rows.tsv >> $O/rot.tsv
env FNFUZZ_COVBLOCKS=$O/blocks.tsv FNFUZZ_COVOUT=$O/covout.txt $P/cov/fnfuzz_cov $O/led.tsv $ST $HD 300 > $O/head.out 2> $O/head.err; echo $? > $O/head.rc
env FNFUZZ_LISTDIFFS=1 $U/fnf_F/fnfuzz_F344b $O/same.tsv $ST $O/stockcopy 300 > $O/same.out 2> $O/same.err; echo $? > $O/same.rc
env FNFUZZ_LISTDIFFS=1 $U/fnf_F/fnfuzz_F344b $O/rot.tsv $ST $HD 300 > $O/rot.out 2> $O/rot.err; echo $? > $O/rot.rc
chk99x=$(grep -c 'st=99' $O/head.out); [ "$chk99x" -gt 100 ] && echo "$(date "+%b %d %H:%M:%S") PREFLIGHT WARN j448 $L $RUN st=99 lines $chk99x" >> $U/inflight.txt
echo "$(date "+%b %d %H:%M:%S") j448 $L $RUN done" >> $U/inflight.txt
touch $O/DONE
)
done; done
