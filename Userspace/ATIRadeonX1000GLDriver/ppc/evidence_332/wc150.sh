cd $HOME/rung3/fnf_F; FZ=$PWD/fnfuzz_F13; S=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; BF=$HOME/rung3/gld_khan330/gld_link/ATIRadeonX1000GLDriver_renamed; O=d_330c/row5
export FNFUZZ_MASKWORDS=c2c8 FNFUZZ_ALARM_US=600000000 FNFUZZ_STACKFILL=0 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_gld.tsv
{ printf 'handle SIGALRM nostop noprint pass\nbreak child\nrun\nbreak *($r3+0x9f2ac)\ncontinue\nprintf "S pc=%%x r25=%%x r23=%%x r26=%%x r6=%%x r0=%%x\\n", $pc, $r25, $r23, $r26, $r6, $r0\nquit\n'; } > e4k/gdbwcS
{ printf 'handle SIGALRM nostop noprint pass\nbreak child\nrun\nbreak *($r3+0xaabb0)\ncontinue\nprintf "R pc=%%x r9=%%x r15=%%x r0=%%x r24=%%x\\n", $pc, $r9, $r15, $r0, $r24\nquit\n'; } > e4k/gdbwcR
for im in S R; do echo "== $im"; FNFUZZ_ONE=$im:150 gdb -batch -x e4k/gdbwc$im --args $FZ $O/led_fixed.tsv $S $BF 300 gld_initContextHardwareState 2>&1 | grep -a "^S pc\|^R pc\|signal\|Error" | cut -c1-140; done
