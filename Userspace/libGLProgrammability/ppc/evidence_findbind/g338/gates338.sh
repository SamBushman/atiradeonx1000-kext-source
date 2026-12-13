# usage: gates338.sh NEWSHA FA_OFF FC_OFF ANCHOR_OFF  - #338 gates: BindingTable__FindAttribBindingLocationByName stock vs new image (controls: copy, mismatch)
# real/copy runs: ledger = the Attrib row only; any 'RANDOM ARENA' SPEC line in them is a GATE-FAIL (the row did not run in-domain). The mismatch control rotates two rows' rebuilt addresses (Attrib <-> ClientUniform);
# its ClientUniform row has no func block in the Attrib specs, so RANDOM ARENA is expected there and is not checked.
cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F22; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; NEW=$HOME/rung3/us_$1/sbs/libGLProgrammability.dylib; P=d_f_r1/f13; O=$P/g338; mkdir -p $O; cp $S $O/stock_copy.dylib
export FNFUZZ_ALARM_US=5000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv FNFUZZ_ARENA_KB=512
flt() { grep -a "^SPEC \|^DIFF\|^DT \|^ND \|^fnfuzz:\|^RESULT" | sed -e "s/ f1=[0-9a-f]*//" -e "s/ | args.*//" | cut -c1-300; }
T=$(printf "\t")
FA="181${T}BindingTable__FindAttribBindingLocationByName${T}97bb0f58${T}$2${T}228${T}pp${T}v"
FC="184${T}BindingTable__FindClientUniformBindingLocationByName${T}97bb181c${T}$3${T}264${T}pp${T}v"
{ echo "#anchor${T}_AddAtom${T}97b85cd8${T}$4"; echo "$FA"; } > $O/fa2.tsv
{ echo "#anchor${T}_AddAtom${T}97b85cd8${T}97b85cd8"; echo "181${T}BindingTable__FindAttribBindingLocationByName${T}97bb0f58${T}97bb0f58${T}228${T}pp${T}v"; } > $O/fa2_copy.tsv
{ echo "#anchor${T}_AddAtom${T}97b85cd8${T}$4"; echo "181${T}BindingTable__FindAttribBindingLocationByName${T}97bb0f58${T}$3${T}228${T}pp${T}v"; echo "184${T}BindingTable__FindClientUniformBindingLocationByName${T}97bb181c${T}$2${T}264${T}pp${T}v"; } > $O/fa2_mis.tsv
for SP in glp_findbind_spec glp_findattrib_hit_m glp_findattrib_hit_n; do
  for K in new copy mis; do
    case $K in new) L=$O/fa2.tsv; I=$NEW;; copy) L=$O/fa2_copy.tsv; I=$O/stock_copy.dylib;; mis) L=$O/fa2_mis.tsv; I=$NEW;; esac
    echo "== $SP, stock vs $K, 600 trials"
    FNFUZZ_GRAPHSPEC=$P/$SP.txt $FZ $L $S $I 600 > $O/run_${SP}_$K.full 2>&1
    flt < $O/run_${SP}_$K.full
    if [ $K != mis ] && grep -aq "RANDOM ARENA" $O/run_${SP}_$K.full; then echo "GATE-FAIL: a ledger row ran a RANDOM ARENA (not in-domain)"; fi
  done
done
echo G338DONE
