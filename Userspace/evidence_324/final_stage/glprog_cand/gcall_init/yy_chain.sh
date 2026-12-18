# yy_chain.sh : yylex under glp_yy2_spec.txt, real/sc/rot on b7f2a7aa then d230ada0 (fork G)
cd $HOME/rung3/g181_g1 || exit 1
export IMP=1 FNFUZZ_GCALL_REALHEAP=1 FNFUZZ_ARENA_KB=512 FNFUZZ_GMHEAP_KB=200 SPEC=glp_yy2_spec.txt
export LED=led_yy.tsv OUT=out_${TAG:-yy}_b7 ROTNAMES=${ROTNAMES:-yylex} ROTOFF=e830 GB=$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib
rm -rf $OUT; for m in real sc rot; do sh gc_run.sh $m ${N:-200}; done
export LED=led_yy_d2.tsv OUT=out_${TAG:-yy}_d2 ROTOFF=e850 GB=$HOME/rung3/us_d230ada0/sbs/libGLProgrammability.dylib
rm -rf $OUT; for m in real sc rot; do sh gc_run.sh $m ${N:-200}; done
echo YYCHAIN DONE > ${TAG:-yy}_chain.done
