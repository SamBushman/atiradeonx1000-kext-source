#!/bin/sh
# usage: run1.sh S|R trial [extra env assignments...]  -- one in-process trial of unw39 (no handlers), fork G
cd $HOME/rung3/fnf_F || exit 1
SD=$1; TR=$2; shift 2
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
export FNFUZZ_GRAPHSPEC=$HOME/rung3/fnf_F/d_solver/specs/un_mdestroy.spec FNFUZZ_ARENA_KB=512
export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv
export FNFUZZ_LAND=97c16634:1f14:97c16650:1f30:-1 FNFUZZ_ENDON=__Unwind_Resume,___cxa_call_unexpected
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_b27c03f7/sbs/libGLProgrammability.dylib
env "$@" FNFUZZ_ONE=$SD:$TR $HOME/rung3/g181_g1/fnfuzz_stubfn_cov16 d_unw/out/unw39.tsv $ST $GB 20 __ZNSs4_Rep10_M_destroyERKSaIcE
echo rc=$?
