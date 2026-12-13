cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F12; S=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; BF=$HOME/rung3/gld_khan330/gld_link/ATIRadeonX1000GLDriver_renamed; BU=$HOME/rung3/gld_159171a8/gld_link/ATIRadeonX1000GLDriver_renamed
O=d_330c/row5; mkdir -p $O; cp $S $O/stock_copy
export FNFUZZ_MASKWORDS=c2c8 FNFUZZ_ALARM_US=600000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_VERBOSE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_gld.tsv
N=gld_initContextHardwareState
row() { awk -F'\t' -v n=$N '$2==n' $1; }; anc() { grep -a '^#anchor' $1 | head -1; }
{ anc d_330c/led_gld_khan330_imp.tsv; row d_330c/led_gld_khan330_imp.tsv; } > $O/led_fixed.tsv
{ anc d_330c/led_gld_159171a8_imp.tsv; row d_330c/led_gld_159171a8_imp.tsv; } > $O/led_unfixed.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3; print;next} {$4=$3; print}' $O/led_fixed.tsv > $O/led_copy.tsv
D=$(awk '$1=="gld_initContextDispatch"{print $2}' e4k/nm_gld_khan330.txt | sed 's/^0*//')
awk -F'\t' -v d=$D 'BEGIN{OFS="\t"} /^#anchor/{print;next} {$4=d; print}' $O/led_fixed.tsv > $O/led_mismatch.tsv
echo "anchor lines: fixed `head -1 $O/led_fixed.tsv | cut -f2-4`; copy `head -1 $O/led_copy.tsv | cut -f2-4`; mismatch `head -1 $O/led_mismatch.tsv | cut -f2-4`"
for st in fixed copy mismatch unfixed; do
  case $st in fixed) B=$BF;; copy) B=$O/stock_copy;; mismatch) B=$BF;; unfixed) B=$BU;; esac
  echo "== $st (F12, mask c2c8, alarm 600s, LISTDIFFS=2, VERBOSE)"
  $FZ $O/led_$st.tsv $S $B 300 > $O/full_$st.txt 2>&1
  grep -a "^NDSUM\|^ND \|   ND\|^WARNING\|^UNINF\|^DIFF\|^fnfuzz:\|^RESULT" $O/full_$st.txt | cut -c1-330
  echo "trial lines AT/DT: $(grep -a -c '^AT\|^DT' $O/full_$st.txt); trial 150: $(grep -a ' trial 150 mode' $O/full_$st.txt | grep -a '^AT\|^DT\|^ND' | cut -c1-260)"
done
echo ROW5DONE
