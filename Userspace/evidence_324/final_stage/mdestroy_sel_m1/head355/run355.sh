#!/bin/sh
# usage: run355.sh TAG SSITE RSITE SPAD RPAD SEL MODE(real|sc) -- 20-trial _M_destroy landing on the head355 candidate (fork G, #357)
cd $HOME/rung3/fnf_F || exit 1
T=$1; LAND=$2:$3:$4:$5:$6; M=$7; D=$HOME/rung3/glp354/m355
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
export FNFUZZ_GRAPHSPEC=$HOME/rung3/fnf_F/d_solver/specs/un_mdestroy.spec FNFUZZ_ARENA_KB=512 FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv
export FNFUZZ_ENDON=__Unwind_Resume,___cxa_call_unexpected FNFUZZ_LAND=$LAND
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_cd44c074/sbs/libGLProgrammability.dylib; SC=$PWD/d_ctl/stock_copy.dylib
printf "#anchor\t_AddAtom\t97b85cd8\tdd40\n437\t__ZNSs4_Rep10_M_destroyERKSaIcE\t97c165cc\t1eec\t132\tpn\tv\n" > $D/led355.tsv
if [ $M = sc ]; then printf "#anchor\t_AddAtom\t97b85cd8\t97b85cd8\n437\t__ZNSs4_Rep10_M_destroyERKSaIcE\t97c165cc\t97c165cc\t132\tpn\tv\n" > $D/led355sc.tsv; L=$D/led355sc.tsv; IMG=$SC; else L=$D/led355.tsv; IMG=$GB; fi
$HOME/rung3/g181_g1/fnfuzz_stubfn_cov16 $L $ST $IMG 20 __ZNSs4_Rep10_M_destroyERKSaIcE > $D/$T.out 2> $D/$T.err
grep -a "^AT\|^DT" $D/$T.out | sed "s/.*stock st=\([0-9]*\) r3=\([0-9a-f]*\).*rebuilt st=\([0-9]*\) r3=\([0-9a-f]*\).*/\1 \3/" | sort | uniq -c | tr "\n" ";"; echo; grep -a "^fnfuzz:" $D/$T.out | cut -c1-160
