#!/bin/sh
# usage: catchgdb5.sh S|R -- gdb: backtrace at every stubbed import call of the allocate catch-frame trial 0 (fork G, root cause of stock 23 vs head 19 calls)
cd $HOME/rung3/fnf_F || exit 1
SD=$1; D=$HOME/rung3/glp354/catch
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=0
export FNFUZZ_GRAPHSPEC=$HOME/rung3/glp354/catch_alloc.spec FNFUZZ_DATA=$HOME/rung3/glp354/catch_alloc_h355.data FNFUZZ_ARENA_KB=512 FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv FNFUZZ_FAULT=malloc:1:NULL FNFUZZ_ENDON=__Unwind_Resume
export FNFUZZ_CFLIB=$HOME/rung3/glp354/libcatchframe.dylib FNFUZZ_CFADDRS=97c1992c,97c19134,97c19308,bd5f0,2854,bda10,a7b7e02c,ebedc
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_81e1eebe/sbs/libGLProgrammability.dylib
NAME=__ZNSt24__default_alloc_templateILb1ELi0EE8allocateEm
printf "set breakpoint pending on\nbreak *0x1dde070\ncommands\np/x \$r3\nx/4wx \$r3\nx/1wx \$r3+12\ncontinue\nend\nrun\nquit\n" > $D/gdbc5.cmd
FNFUZZ_ONE=$SD:0 gdb -batch -x $D/gdbc5.cmd --args $HOME/rung3/g181_g1/fnfuzz_stubfn_cov17 $D/led2_real.tsv $ST $GB 20 $NAME > $D/gdb6a_$SD.txt 2>&1
grep -a -c "^#0" $D/gdb6a_$SD.txt
