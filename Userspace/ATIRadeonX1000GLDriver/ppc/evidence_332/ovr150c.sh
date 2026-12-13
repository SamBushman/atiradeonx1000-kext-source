cd $HOME/rung3/fnf_F; FZ=$PWD/fnfuzz_F13; S=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; BF=$HOME/rung3/gld_khan330/gld_link/ATIRadeonX1000GLDriver_renamed; O=d_330c/row5
export FNFUZZ_MASKWORDS=c2c8 FNFUZZ_ALARM_US=600000000 FNFUZZ_STACKFILL=0 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_gld.tsv
{ printf 'handle SIGALRM nostop noprint pass\nbreak child\nrun\nbreak *($r3+0x9f440)\ncontinue\nset $b=$r3\ndelete 2\nprintf "BUF=%%x\\n", $b\nwatch *(int*)($b+0x14)\nwatch *(int*)($b+0x18)\nwatch *(int*)($b+0x1c)\nwatch *(int*)($b+0x20)\n'
  i=0; while [ $i -lt 4 ]; do printf 'continue\nprintf "HIT pc=%%x\\n", $pc\nx/12wx $b\n'; i=$((i+1)); done; printf 'quit\n'; } > e4k/gdbovr3
FNFUZZ_ONE=S:150 gdb -batch -x e4k/gdbovr3 --args $FZ $O/led_fixed.tsv $S $BF 300 gld_initContextHardwareState 2>&1 | grep -a "BUF\|HIT\|^0x\|exited" | cut -c1-120 | head -40
