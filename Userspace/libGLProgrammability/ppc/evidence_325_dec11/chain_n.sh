# Dec 11 rerun on current harness gs85r; sequential, one fuzz parent
cd $HOME/rung3/fnf_237
O=$HOME/rung3/fnf_E/c325
H=../gleng_fz/fnfuzz_gs85r
L=$HOME/rung3/fnf_E/fz/led_glprog_k325.tsv
SG=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib
run() { # tag ledger newdylib extra-env
  tag=$1; led=$2; ng=$3
  ( export FNFUZZ_STACKFILL=0 FNFUZZ_NANCANON=1
    if [ $4 = runinit ]; then export FNFUZZ_RUNINIT=1 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_LISTUNINF=1; fi
    $H $led $SG $ng 60 < /dev/null 2>&1 | grep -aE "^(DIFF|NONDET|UNINIT|UNINF|RUN|fnfuzz:|RESULT)|READS" | cut -c1-300 > $O/n_$tag.out )
  echo done > $O/n_$tag.done
}
run k325_plain   $L $HOME/rung3/us_k325/sbs/libGLProgrammability.dylib plain
run k325_runinit $L $HOME/rung3/us_k325/sbs/libGLProgrammability.dylib runinit
run bad_plain    $L $O/bad.dylib plain
run sc_plain     $O/led_sc.tsv $HOME/rung3/fnf_E/oom/stock.dylib plain
echo all > $O/n_chain.done
