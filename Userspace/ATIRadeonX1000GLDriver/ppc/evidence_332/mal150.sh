cd $HOME/rung3/fnf_F; FZ=$PWD/fnfuzz_F13; S=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; BF=$HOME/rung3/gld_khan330/gld_link/ATIRadeonX1000GLDriver_renamed; O=d_330c/row5
export FNFUZZ_MASKWORDS=c2c8 FNFUZZ_ALARM_US=600000000 FNFUZZ_STACKFILL=0 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_gld.tsv
for im in S R; do
 { printf 'handle SIGALRM nostop noprint pass\nbreak child\nrun\nbreak malloc\n'; i=0; while [ $i -lt 40 ]; do printf 'continue\nprintf "MALLOC size=%%x lr=%%x\\n", $r3, $lr\nfinish\nprintf "  ret=%%x\\n", $r3\n'; i=$((i+1)); done; printf 'quit\n'; } > e4k/gdbm150$im
 echo "== $im trial 150"; FNFUZZ_ONE=$im:150 gdb -batch -x e4k/gdbm150$im --args $FZ $O/led_fixed.tsv $S $BF 300 gld_initContextHardwareState 2>&1 | grep -a '^MALLOC\|^  ret\|exited' | paste - - | cut -c1-80 | head -30
done
