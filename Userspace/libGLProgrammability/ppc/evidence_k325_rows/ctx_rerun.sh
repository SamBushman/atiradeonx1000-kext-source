# k325 ctx-ledger DIFF rows (plain run with 0.3 s watchdog) rerun with FNFUZZ_ALARM_US=30000000, F13 harness, 300 trials
cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F13; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; B=$HOME/rung3/us_k325/sbs/libGLProgrammability.dylib; L=full/full_glprogk325_ctx.tsv; O=d_f_ctxre
mkdir -p $O; cp $S $O/stock_copy.dylib
NAMES="_PPEmulatorProgramInitialiseHandleBanks __ZN14TPoolAllocatorD4Ev BindingTable__ClearInternalBindings _BitSetNew _HashSetNew _InstructionFree _RegisterAdd __ZdaPv ___initialize_Cplusplus _glpDisassemble1Op GetSymbolTable Binding__GetString BindingTable__FindAttribBindingLocationByName BindingTable__FindClientUniformBindingLocationByName TGenericLinker__getActiveUniform TGenericLinker__getActiveAttrib"
: > $O/led_real.tsv; head -1 $L >> $O/led_real.tsv
for n in $NAMES; do awk -F'\t' -v n=$n '$2==n' $L >> $O/led_real.tsv; done
awk -F'\t' 'BEGIN{OFS="\t"}{if(/^#anchor/){$4=$3}else if(!/^#/){$4=$3};print}' $O/led_real.tsv > $O/led_copy.tsv
export FNFUZZ_ALARM_US=30000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1
echo "== real $(date)"; $FZ $O/led_real.tsv $S $B 300 2>&1 | grep -a "^DIFF\|^UNINF\|^ND \|^fnfuzz:\|^RESULT" | cut -c1-420
echo "== copy $(date)"; $FZ $O/led_copy.tsv $S $O/stock_copy.dylib 300 2>&1 | grep -a "^DIFF\|^UNINF\|^ND \|^fnfuzz:\|^RESULT" | cut -c1-300
echo CTXREDONE $(date)
