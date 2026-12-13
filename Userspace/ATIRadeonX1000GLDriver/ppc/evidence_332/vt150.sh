cd $HOME/rung3/fnf_F; FZ=$PWD/fnfuzz_F13; S=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; O=d_330c/row6
export FNFUZZ_MASKWORDS=c2c8 FNFUZZ_ALARM_US=600000000 FNFUZZ_STACKFILL=0 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_gld.tsv
for T in fixed:gld_khan330:0x29da0:0xf66d8:0xf696c:0xf699c unfixed:gld_159171a8:0x29d80:0xf66b8:0xf694c:0xf697c; do
 IFS=: read K I E A1 A2 A3 <<EOT
$T
EOT
 B=$HOME/rung3/$I/gld_link/ATIRadeonX1000GLDriver_renamed
 { printf 'handle SIGALRM nostop noprint pass\nbreak child\nrun\nset $e=$r3\nprintf "ENTRY=%%x\\n", $e\n'
   for A in $A1 $A2 $A3; do printf 'break *($e+(%s-%s))\n' $A $E; done
   i=0; while [ $i -lt 3 ]; do printf 'continue\nprintf "BCTRL pc-off=%%x ctr=%%x ctr-entry+imgentry=%%x\\n", $pc-$e+%s, $ctr, $ctr-$e+%s\n' $E $E; i=$((i+1)); done; printf 'quit\n'; } > e4k/gdbvt_$K
 echo "== $K ($I, entry image addr $E, bctrl at $A1 $A2 $A3)"
 FNFUZZ_ONE=R:150 gdb -batch -x e4k/gdbvt_$K --args $FZ $O/led_$K.tsv $S $B 300 gld_initContextHardwareState 2>&1 | grep -a "ENTRY\|BCTRL\|signal" | cut -c1-140
done
