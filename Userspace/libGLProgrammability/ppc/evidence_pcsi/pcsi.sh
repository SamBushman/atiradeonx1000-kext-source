cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F13; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; B=$HOME/rung3/us_k325/sbs/libGLProgrammability.dylib; L=full/full_glprogk325_imp.tsv; O=d_f_r1/f13/pcsi; mkdir -p $O
cp $S $O/stock_copy.dylib
awk -F'\t' '/^#/{print;next} $2=="_PPCConstantsAndScratchInitialise"' $L > $O/led_real.tsv
awk -F'\t' 'BEGIN{OFS="\t"}{if(/^#anchor/){$4=$3}else if(!/^#/){$4=$3};print}' $O/led_real.tsv > $O/led_copy.tsv
export FNFUZZ_ALARM_US=30000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv
echo "== real"; $FZ $O/led_real.tsv $S $B 300 2>&1 | grep -a "^DIFF\|^fnfuzz:\|^RESULT" | cut -c1-420
echo "== copy"; $FZ $O/led_copy.tsv $S $O/stock_copy.dylib 300 2>&1 | grep -a "^DIFF\|^fnfuzz:\|^RESULT" | cut -c1-300
