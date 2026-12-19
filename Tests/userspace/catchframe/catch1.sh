#!/bin/sh
# usage: catch1.sh TAG MODE(real|sc) [TRIALS] -- fork G Dec 19: catch-frame test, real throw from the stubbed _pthread_mutex_lock inside std::string::_Rep::_M_destroy (pad 97c16650, exception-spec) on the head image 81e1eebe
cd $HOME/rung3/fnf_F || exit 1
T=$1; M=$2; N=${3:-20}; D=$HOME/rung3/glp354/catch; mkdir -p $D
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
export FNFUZZ_GRAPHSPEC=$HOME/rung3/fnf_F/d_solver/specs/un_mdestroy.spec FNFUZZ_ARENA_KB=512 FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv
[ -n "$CATCH_ENV" ] && export $CATCH_ENV
export FNFUZZ_CFLIB=$HOME/rung3/glp354/libcatchframe.dylib FNFUZZ_THROWAT=_pthread_mutex_lock:1
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_81e1eebe/sbs/libGLProgrammability.dylib; SC=$PWD/d_ctl/stock_copy.dylib
if [ $M = sc ]; then printf "#anchor\t_AddAtom\t97b85cd8\t97b85cd8\n437\t__ZNSs4_Rep10_M_destroyERKSaIcE\t97c165cc\t97c165cc\t132\tpn\ti\n" > $D/led_sc.tsv; L=$D/led_sc.tsv; IMG=$SC; export FNFUZZ_CFADDRS=97c1992c,97c19134,97c19308,97c1992c,97c19134,97c19308
else printf "#anchor\t_AddAtom\t97b85cd8\tdd40\n437\t__ZNSs4_Rep10_M_destroyERKSaIcE\t97c165cc\t1eec\t132\tpn\ti\n" > $D/led_real.tsv; L=$D/led_real.tsv; IMG=$GB; export FNFUZZ_CFADDRS=97c1992c,97c19134,97c19308,bd5f0,2854,bda10; fi
$HOME/rung3/g181_g1/fnfuzz_stubfn_cov17 $L $ST $IMG $N __ZNSs4_Rep10_M_destroyERKSaIcE > $D/$T.out 2> $D/$T.err
grep -a "^AT\|^DT" $D/$T.out | sed "s/.*stock st=\([0-9]*\) r3=\([0-9a-f]*\).*rebuilt st=\([0-9]*\) r3=\([0-9a-f]*\).*/stock \1 rebuilt \3/" | sort | uniq -c | tr "\n" ";"; echo; grep -a "^fnfuzz:\|RESULT" $D/$T.out | cut -c1-170; head -3 $D/$T.err | cut -c1-200
