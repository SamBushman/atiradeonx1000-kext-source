ulimit -u 280
R=$HOME/rung3; cd $R/g181
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_ARENA_KB=512 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_FLOATARGS=1 FNFUZZ_ALARM_US=2000000
ST=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; HD=$R/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed
# S: table pointer slot at base+0x1e88c8 ; R: slot at ?  -> use dump of 0x1f00 bytes from the table start
for w in S R; do
  if [ $w = S ]; then A=0x1d34160; SLOT=0x1f058c8; else A=0x2930470; SLOT=$1; fi
  printf "set confirm off\nbreak *$A\nrun\nset \$t = *(unsigned int*)$SLOT\nprintf \"tab=%%x\\\\n\", \$t\ndump binary memory ar/tab_$w.bin \$t \$t+0x2000\ndetach\nquit\n" > gdbt_$w.cmd
  FNFUZZ_ONE=$w:1 gdb -batch -x gdbt_$w.cmd --args $R/fnf_F/fnfuzz_F344 gldF/gldptr_rz.h.tsv $ST $HD 12 gld_applyPbufferToRenderFlags 2>&1 | grep -E "^tab=|rror|Cannot"
done
