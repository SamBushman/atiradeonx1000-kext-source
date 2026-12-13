cd $HOME/rung3/fnf_F; FZ=$PWD/fnfuzz_F13; S=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; BF=$HOME/rung3/gld_khan330/gld_link/ATIRadeonX1000GLDriver_renamed; O=d_330c/row5
export FNFUZZ_MASKWORDS=c2c8 FNFUZZ_ALARM_US=600000000 FNFUZZ_STACKFILL=0 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_gld.tsv
for im in S R; do
 { printf 'handle SIGALRM nostop noprint pass\nbreak child\nrun\nprintf "ENTRY=%%x\\n", $r3\nbreak malloc\ncontinue\ncontinue\ncontinue\ncontinue\nprintf "4th malloc size=%%x\\n", $r3\nbt 6\nx/2wx $sp\nprintf "lr-chain: %%x %%x\\n", *(int*)($sp+8), *(int*)(*(int*)$sp+8)\nquit\n'; } > e4k/gdbm150b$im
 echo "== $im"; FNFUZZ_ONE=$im:150 gdb -batch -x e4k/gdbm150b$im --args $FZ $O/led_fixed.tsv $S $BF 300 gld_initContextHardwareState 2>&1 | grep -a 'ENTRY\|4th\|^#\|lr-chain' | cut -c1-120
done
