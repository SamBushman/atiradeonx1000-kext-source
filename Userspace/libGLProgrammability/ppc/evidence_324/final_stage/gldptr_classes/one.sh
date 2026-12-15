# one.sh LEDGER FUNC TRIAL  : ONERUN S/R, then gdb S:T and R:T
ulimit -u 280
R=$HOME/rung3; cd $R/g181
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_ARENA_KB=512 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_FLOATARGS=1 FNFUZZ_ALARM_US=2000000
ST=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; HD=$R/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed
L=$1; F=$2; T=$3
for g in 1 0; do for w in S R; do echo "== ONERUN GUARD=$g $w:$T"; FNFUZZ_GUARD=$g FNFUZZ_ONE=$w:$T FNFUZZ_ONERUN=1 $R/fnf_F/fnfuzz_F344 $L $ST $HD 12 $F 2>&1 | grep -E "^stock|^rebuilt" | cut -c1-170; done; done
for w in S R; do echo "== GDB $w:$T"; FNFUZZ_ONE=$w:$T gdb -batch -x gdb_vsdis.cmd --args $R/fnf_F/fnfuzz_F344 $L $ST $HD 12 $F 2>&1 | grep -v "^warning\|^$\|Reading symbols\|^\.\.\|^ *done\|interposer" | head -24 | cut -c1-150; done
