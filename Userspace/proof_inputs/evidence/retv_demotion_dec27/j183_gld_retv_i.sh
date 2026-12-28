export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
ulimit -u 280
cd $HOME/rung3/fnf_F || exit 1; H=$HOME/rung3/fnf_F/h7; U=$HOME/rung3; P=$U/proof_h
HD=$U/gld_78b9ceda/gld_link/ATIRadeonX1000GLDriver_renamed; ST=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver
[ "$(md5 -q $HD)" = 20782dd9f79c8d4312cc3d0e5a267a35 ] || { echo wrong-image; exit 1; }
export IMG=$HD
echo "$(date "+%b %d %H:%M:%S") pid=$$ j183 GLDriver 12 rz rows (G audit 8467a9697 ret-v demotions) rerun typed ret i, plain ledger, 100 trials SEEDOFF 5000, head+same+rot, image 20782dd9 (fork H)" >> $U/inflight.txt
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG_EVERY=50 FNFUZZ_SEEDOFF=5000 FNFUZZ_LISTCTX=1
O=$H/gldretv_i; mkdir -p $O
cat > $O/names.txt <<N
psnFormatRegister
ildisPrintTexelOffsets
ildisPrintFilterName
ildisPrintFilterModes
ildisPrintShadowMode
ildisPrintBoundComponent
ildisPrintDclptCoordMode
ildisPrintDcldefComponent
ildisPrintDcldefComponents
R520SchedModel__vslot2_reset
ildisPrintCmpVal
ildisPrintUsage
N
cat $H/led123/gld123_1.tsv $H/led123/gld123_3.tsv | awk -F'\t' 'NR==FNR{n[$1]=1;next} /^#/{if(!s[$0]++)print;next} ($2 in n){OFS="\t";$7="i";print}' $O/names.txt - > $O/in.tsv
cat $H/led123/b123_1.tsv $H/led123/b123_3.tsv > $O/blocks_all.tsv
awk -F'\t' 'NR==FNR{if(!/^#/)i[$1]=1;next} ($1 in i)' $O/in.tsv $O/blocks_all.tsv > $O/blocks.tsv
echo "rows $(grep -vc '^#' $O/in.tsv) blocks $(wc -l < $O/blocks.tsv)" >> $U/inflight.txt
python3 $U/fnf_F/retchk.py $O/in.tsv GLDriver --fix $O/ledger.tsv || exit 1
sh $U/fnf_F/retchk.sh $O/ledger.tsv GLDriver || exit 1
cp $P/stockcopy_gld $O/stockcopy
awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3; print; next} /^#/{print;next} {$4=$3; print}' $O/ledger.tsv > $O/same.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next} {k++; r[k]=$0; a[k]=$4} END{for(i=1;i<=k;i++){n=split(r[i],f,"\t"); f[4]=a[(i%k)+1]; s=f[1]; for(c=2;c<=n;c++) s=s"\t"f[c]; print s}}' $O/ledger.tsv > $O/rot.tsv
FNFUZZ_COVBLOCKS=$O/blocks.tsv FNFUZZ_COVOUT=$O/covout.txt $P/cov/fnfuzz_cov $O/ledger.tsv $ST $HD 100 > $O/head.out 2> $O/head.err; echo $? > $O/head.rc
env FNFUZZ_LISTDIFFS=1 $U/fnf_F/fnfuzz_F344b $O/same.tsv $ST $O/stockcopy 100 > $O/same.out 2> $O/same.err; echo $? > $O/same.rc
env FNFUZZ_LISTDIFFS=1 $U/fnf_F/fnfuzz_F344b $O/rot.tsv $ST $HD 100 > $O/rot.out 2> $O/rot.err; echo $? > $O/rot.rc
touch $O/DONE
echo "$(date "+%b %d %H:%M:%S") j183 done" >> $U/inflight.txt
