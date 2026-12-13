cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F13; S=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; O=d_330c/cls13; mkdir -p $O; cp $S $O/stock_copy
BF=$HOME/rung3/gld_khan330/gld_link/ATIRadeonX1000GLDriver_renamed; BU=$HOME/rung3/gld_159171a8/gld_link/ATIRadeonX1000GLDriver_renamed
for L in gld_khan330 gld_159171a8; do grep -a "^DIFF\|^NDSUM" d_330c/audit13/${L}_imp.full | awk '{print $2}'; done | sort -u > $O/rows.txt
wc -l < $O/rows.txt
for T in fixed:gld_khan330 unfixed:gld_159171a8; do K=${T%%:*}; L=${T##*:}
  awk -F'\t' 'NR==FNR{r[$1]=1;next} /^#/{print;next} ($2 in r)' $O/rows.txt d_330c/led_${L}_imp.tsv > $O/led_$K.tsv
  awk -F'\t' 'BEGIN{OFS="\t"} {if($0 ~ /^#anchor/){$4=$3}else if(!/^#/){$4=$3}; print}' $O/led_$K.tsv > $O/led_copy_$K.tsv
done
wc -l $O/led_*.tsv
export FNFUZZ_ALARM_US=600000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_gld.tsv
$FZ $O/led_fixed.tsv $S $BF 300 > $O/full_fixed.txt 2>&1 &
$FZ $O/led_unfixed.tsv $S $BU 300 > $O/full_unfixed.txt 2>&1 &
wait
$FZ $O/led_copy_fixed.tsv $S $O/stock_copy 300 > $O/full_copy_fixed.txt 2>&1 &
FNFUZZ_LISTDIFFS=2 FNFUZZ_VERBOSE=1 $FZ $O/led_fixed.tsv $S $BF 300 > $O/full_fixed_verbose.txt 2>&1 &
FNFUZZ_LISTDIFFS=2 FNFUZZ_VERBOSE=1 $FZ $O/led_unfixed.tsv $S $BU 300 > $O/full_unfixed_verbose.txt 2>&1 &
wait
echo CLS13DONE
