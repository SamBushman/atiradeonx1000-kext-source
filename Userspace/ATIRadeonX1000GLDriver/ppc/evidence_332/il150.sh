cd $HOME/rung3/fnf_F; FZ=$PWD/fnfuzz_F13; S=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; BF=$HOME/rung3/gld_khan330/gld_link/ATIRadeonX1000GLDriver_renamed; O=d_330c/row5
export FNFUZZ_MASKWORDS=c2c8 FNFUZZ_ALARM_US=600000000 FNFUZZ_STACKFILL=0 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_gld.tsv
for im in S R; do
 if [ $im = S ]; then OFF=0x9e700; else OFF=0xaa6e0; fi
 { printf 'handle SIGALRM nostop noprint pass\nbreak child\nrun\nbreak *($r3+%s)\ncontinue\nprintf "ENTRY pc=%%x ctx=%%x out=%%x rec=%%x ilSource=%%x slot=%%x\\n", $pc, $r3, $r4, $r5, $r6, $r7\nprintf "ilSource[0]=%%x ilSource[1]=%%x\\n", *(int*)$r6, *(int*)($r6+4)\nx/12wx *(int*)$r6\nquit\n' $OFF; } > e4k/gdbil$im
 echo "== $im"; FNFUZZ_ONE=$im:150 gdb -batch -x e4k/gdbil$im --args $FZ $O/led_fixed.tsv $S $BF 300 gld_initContextHardwareState 2>&1 | grep -a "ENTRY\|ilSource\|^0x\|signal\|Error" | cut -c1-130
done
