# gdb_watch.sh LEDGER FUNC TRIAL S_ADDR R_ADDR WATCHADDR
ulimit -u 280
R=$HOME/rung3; cd $R/g181
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_ARENA_KB=512 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_FLOATARGS=1 FNFUZZ_ALARM_US=2000000
ST=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; HD=$R/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed
L=$1; F=$2; T=$3; W=$6
for w in S R; do
  if [ $w = S ]; then A=$4; else A=$5; fi
  cat > gdbw_$w.cmd <<EOF
set confirm off
set height 0
break *$A
run
watch *(unsigned short*)$W
continue
info registers pc lr
x/3i \$pc-8
p/x *(unsigned short*)$W
continue
info registers pc lr
x/3i \$pc-8
p/x *(unsigned short*)$W
detach
quit
EOF
  echo "== $w"; FNFUZZ_ONE=$w:$T gdb -batch -x gdbw_$w.cmd --args $R/fnf_F/fnfuzz_F344 $L $ST $HD 12 $F 2>&1 | grep -E "^pc|^lr|^0x|^\\$|Old value|New value|Hardware|Watchpoint" | cut -c1-120 | head -30
done
