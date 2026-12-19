#!/bin/sh
# fork G Dec 19: ROLE-SWAPPED run of the allocate catch-frame row: the HEAD image is loaded as the first ("stock") image, the stock image second ("rebuilt"). If the 23-vs-19 call difference is an artifact of the shared eh object list order, it flips (first-image-tested 19... see README).
cd $HOME/rung3/fnf_F || exit 1
D=$HOME/rung3/glp354/catch
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
awk '{print $1"\t"$3"\t"$2}' $HOME/rung3/glp354/catch_alloc_h355.data > $D/catch_alloc_swapped.data
export FNFUZZ_GRAPHSPEC=$HOME/rung3/glp354/catch_alloc.spec FNFUZZ_DATA=$D/catch_alloc_swapped.data FNFUZZ_ARENA_KB=512 FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv FNFUZZ_FAULT=malloc:1:NULL FNFUZZ_ENDON=__Unwind_Resume
export FNFUZZ_CFLIB=$HOME/rung3/glp354/libcatchframe.dylib FNFUZZ_CFADDRS=bd5f0,2854,bda10,97c1992c,97c19134,97c19308,ebedc,a7b7e02c
HD=$HOME/rung3/us_81e1eebe/sbs/libGLProgrammability.dylib; ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib
NAME=__ZNSt24__default_alloc_templateILb1ELi0EE8allocateEm
printf "#anchor\t_AddAtom\tdd40\t97b85cd8\n437\t$NAME\t24a4\t97c17424\t288\tn\ti\n" > $D/led_swapped.tsv
$HOME/rung3/g181_g1/fnfuzz_stubfn_cov17 $D/led_swapped.tsv $HD $ST 20 $NAME > $D/swapped.out 2> $D/swapped.err
grep -a "^DIFF" $D/swapped.out | cut -c100-420; grep -a "^fnfuzz" $D/swapped.out | cut -c1-120
