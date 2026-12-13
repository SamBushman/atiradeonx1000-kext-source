cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F22; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; OLD=$HOME/rung3/us_k325/sbs/libGLProgrammability.dylib; NEW=$HOME/rung3/us_72825302/sbs/libGLProgrammability.dylib; P=d_f_r1/f13; O=$P/reg
export FNFUZZ_ALARM_US=30000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1
keep() { grep -a "^DIFF\|^UNINF\|^fnfuzz:\|^RESULT\|^ND " | sed -e "s/ f1=[0-9a-f]*//" -e "s/ | args.*//" | cut -c1-300; }
for L in rz ctx imp; do
  if [ $L = imp ]; then export FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv; else unset FNFUZZ_INTERPOSE FNFUZZ_IMPORT_NARGS; fi
  for K in old v4; do I=$OLD; F=$P/x_$L.tsv; [ $K = v4 ] && I=$NEW && F=$P/x_${L}_v4.tsv
    echo "== extra $L $K"; $FZ $F $S $I 300 2>&1 | keep | tee $O/x_${L}_$K.txt | cut -c1-220; done; done
echo REGXDONE
