# usage: ctl336.sh NEWSHA  - the stock-copy and mismatch controls for the #336 utab spec, with the right ledgers
cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F21; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; NEW=$HOME/rung3/us_$1/sbs/libGLProgrammability.dylib; P=d_f_r1/f13; O=$P/g336
export FNFUZZ_ALARM_US=30000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv FNFUZZ_ARENA_KB=512
flt() { grep -a "^DIFF\|^fnfuzz:\|^RESULT" | sed -e "s/ f1=[0-9a-f]*//" -e "s/ | args.*//" | cut -c1-300; }
echo "== v3 $1: stock-copy control (ledger $O/ub2_copy.tsv: rebuilt column = stock addresses; image = copy of the stock dylib), utab spec, 600 trials"
head -3 $O/ub2_copy.tsv | cut -c1-120
FNFUZZ_GRAPHSPEC=$P/glp_findbind_utab_spec.txt $FZ $O/ub2_copy.tsv $S $O/stock_copy.dylib 600 2>&1 | flt
echo "== v3 $1: mismatch control (ledger $O/ub2_mis.tsv, image = new), utab spec, 600 trials"
FNFUZZ_GRAPHSPEC=$P/glp_findbind_utab_spec.txt $FZ $O/ub2_mis.tsv $S $NEW 600 2>&1 | flt
echo CTLDONE
