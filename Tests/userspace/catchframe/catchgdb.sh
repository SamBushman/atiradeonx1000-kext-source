#!/bin/sh
# usage: catchgdb.sh S|R trial -- gdb bt of the abort in the catch-frame test (fork G)
cd $HOME/rung3/fnf_F || exit 1
SD=$1; TR=$2; D=$HOME/rung3/glp354/catch
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
export FNFUZZ_GRAPHSPEC=$HOME/rung3/fnf_F/d_solver/specs/un_mdestroy.spec FNFUZZ_ARENA_KB=512 FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv
export FNFUZZ_CFLIB=$HOME/rung3/glp354/libcatchframe.dylib FNFUZZ_THROWAT=_pthread_mutex_lock:1 FNFUZZ_CFADDRS=97c1992c,97c19134,97c19308,bd5f0,2854,bda10
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_81e1eebe/sbs/libGLProgrammability.dylib
printf "run\nbt 14\ninfo registers pc lr\nquit\n" > $D/gdbc.cmd
FNFUZZ_ONE=$SD:$TR gdb -batch -x $D/gdbc.cmd --args $HOME/rung3/g181_g1/fnfuzz_stubfn_cov17 $D/led_real.tsv $ST $GB 20 __ZNSs4_Rep10_M_destroyERKSaIcE > $D/gdb_$SD$TR.txt 2>&1
grep -a "^#\|signal\|Reason\|^pc\|^lr" $D/gdb_$SD$TR.txt | cut -c1-120
