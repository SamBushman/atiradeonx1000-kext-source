export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
ulimit -u 280
H=$HOME/rung3/fnf_F/h7; U=$HOME/rung3
echo "$(date "+%b %d %H:%M:%S") pid=$$ j432 H GLDriver leaf: 8 gld_decodeProgramOperandOffset_frag_* rows, G gld_leaf_dec28 (ledger c9ee92b9, blocks 029c8dbc, spec e886dfc6), typed v as G ledger, graph profile, 200 trials, head cov + same + rot (cyclic partner order), run + same-spec repeat; adds: first native runs of 8 GLDriver leaf rows (fork H)" >> $U/inflight.txt
for RUN in a b; do
(cd $HOME/rung3/fnf_F || exit 1; H=$HOME/rung3/fnf_F/h7; U=$HOME/rung3; P=$U/proof_h
HD=$U/gld_78b9ceda/gld_link/ATIRadeonX1000GLDriver_renamed; ST=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver
[ "$(md5 -q $HD)" = 20782dd9f79c8d4312cc3d0e5a267a35 ] || { echo wrong-image; exit 1; }
SP=$H/gldleaf28/auto_gld_leaf.spec; [ "$(md5 -q $SP)" = e886dfc6c73260284a58d8fe1fa02195 ] || { echo wrong-spec; exit 1; }
O=$H/gldleaf28_run${RUN}; mkdir -p $O
cp $H/gldleaf28/ledger_gld_leaf_frags.tsv $O/led0.tsv; cp $H/gldleaf28/blocks_gld_leaf_frags.tsv $O/blocks.tsv; cp $SP $O/spec.used; md5 -q $SP > $O/spec.md5
python3 $U/fnf_F/retchk.py $O/led0.tsv GLDriver --fix $O/led.tsv > $O/retchk.out 2>&1; tail -3 $O/retchk.out >> $U/inflight.txt
export IMG=$HD FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_ARENA_KB=256 FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$SP FNFUZZ_SEEDOFF=0
cp $ST $O/stockcopy
awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3;print;next} /^#/{print;next}{$4=$3;print}' $O/led.tsv > $O/same.tsv
awk -F'\t' -v PM="42015:42006,42006:42007,42007:42008,42008:42009,42009:42010,42010:42011,42011:42012,42012:42015" 'BEGIN{OFS="\t"; n=split(PM,pp,","); for(i=1;i<=n;i++){split(pp[i],q,":"); part[q[1]]=q[2]}} /^#/{print;next} {id[$1]=$4; row[$1]=$0; ord[++k]=$1} END{for(i=1;i<=k;i++){m=split(row[ord[i]],f,"\t"); f[4]=id[part[ord[i]]]; s=f[1]; for(c=2;c<=m;c++) s=s"\t"f[c]; print s}}' $O/led.tsv > $O/rot.tsv
env FNFUZZ_COVBLOCKS=$O/blocks.tsv FNFUZZ_COVOUT=$O/covout.txt $P/cov/fnfuzz_cov $O/led.tsv $ST $HD 200 > $O/head.out 2> $O/head.err; echo $? > $O/head.rc
env FNFUZZ_LISTDIFFS=1 $U/fnf_F/fnfuzz_F344b $O/same.tsv $ST $O/stockcopy 200 > $O/same.out 2> $O/same.err; echo $? > $O/same.rc
env FNFUZZ_LISTDIFFS=1 $U/fnf_F/fnfuzz_F344b $O/rot.tsv $ST $HD 200 > $O/rot.out 2> $O/rot.err; echo $? > $O/rot.rc
echo "$(date "+%b %d %H:%M:%S") j432 run${RUN} done" >> $U/inflight.txt
touch $O/DONE

) 
done
