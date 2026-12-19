#!/bin/sh
# usage: catch2.sh TAG MODE(real|sc) [TRIALS] [THROWAT] -- fork G Dec 19: catch-frame test on std::__default_alloc_template<true,0>::allocate (cleanup pad 97c17508: Lock destructor then _Unwind_Resume), real throw from a stubbed import below it
cd $HOME/rung3/fnf_F || exit 1
T=$1; M=$2; N=${3:-40}; TA=${4:-_malloc:1}; D=$HOME/rung3/glp354/catch; mkdir -p $D
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
export FNFUZZ_GRAPHSPEC=$HOME/rung3/glp354/catch_alloc.spec FNFUZZ_DATA=$HOME/rung3/glp354/catch_alloc_h355.data FNFUZZ_ARENA_KB=512 FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv
[ -n "$CATCH_ENV" ] && export $CATCH_ENV
export FNFUZZ_CFLIB=$HOME/rung3/glp354/libcatchframe.dylib; [ "$TA" != none ] && export FNFUZZ_THROWAT=$TA
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_81e1eebe/sbs/libGLProgrammability.dylib; SC=$PWD/d_ctl/stock_copy.dylib
NAME=__ZNSt24__default_alloc_templateILb1ELi0EE8allocateEm
if [ $M = sc ]; then printf "#anchor\t_AddAtom\t97b85cd8\t97b85cd8\n437\t$NAME\t97c17424\t97c17424\t288\tn\ti\n" > $D/led2_sc.tsv; L=$D/led2_sc.tsv; IMG=$SC; export FNFUZZ_CFADDRS=97c1992c,97c19134,97c19308,97c1992c,97c19134,97c19308
else printf "#anchor\t_AddAtom\t97b85cd8\tdd40\n437\t$NAME\t97c17424\t24a4\t288\tn\ti\n" > $D/led2_real.tsv; L=$D/led2_real.tsv; IMG=$GB; export FNFUZZ_CFADDRS=97c1992c,97c19134,97c19308,bd5f0,2854,bda10; fi
$HOME/rung3/g181_g1/${COVBIN:-fnfuzz_stubfn_cov17} $L $ST $IMG $N $NAME > $D/$T.out 2> $D/$T.err
grep -a "^AT\|^DT" $D/$T.out | sed "s/.*stock st=\([0-9]*\) r3=\([0-9a-f]*\).*rebuilt st=\([0-9]*\) r3=\([0-9a-f]*\).*/stock \1 rebuilt \3/" | sort | uniq -c | tr "\n" ";"; echo; grep -a "^fnfuzz:\|RESULT\|^DIFF" $D/$T.out | cut -c1-200
