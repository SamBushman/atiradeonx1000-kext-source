#!/bin/sh
# atlog_run.sh - D40 dynamic check driver (G5, Tiger). Fork G Dec 20; NOT RUN. Usage: sh atlog_run.sh OUTDIR
# Needs: atlog built with `gcc -arch ppc -O1 -o atlog atlog.c`; stock copies and head3xx7 images (md5s below).
set -u
OUT=${1:?outdir}; mkdir -p "$OUT"
R=$HOME/rung3
STOCK_GLD=${STOCK_GLD:-$R/stock_copy_gld}            # ppc slice of the stock GLDriver (as #332)
H7_GLD=${H7_GLD:-$R/swap_head/head3xx7/gld_ATIRadeonX1000GLDriver}      # md5 20782dd9f79c8d4312cc3d0e5a267a35
STOCK_VA=${STOCK_VA:-$R/stock_copy_va}; H7_VA=${H7_VA:-$R/swap_head/head3xx7/va_ATIRadeonX1000VADriver}   # 9765732e...
STOCK_GP=${STOCK_GP:-$R/stock_copy_glprog}; H7_GP=${H7_GP:-$R/swap_head/head3xx7/libGLProgrammability.dylib}  # 076704cf...
# GLDriver: ANCHOR _gldCreateContext, INIT_OFF = Compiler__initStaticLocals - _gldCreateContext (stock: ledger addresses 0x115fa0 / 0x6700; head3xx7: object map 0x129bc8 / 0x2230)
ANCH=${ANCH:-_gldCreateContext}
INIT_STOCK=${INIT_STOCK:-0x10f8a0}   # stock Compiler__initStaticLocals 0x115fa0 - stock _gldCreateContext 0x6700
INIT_H7=${INIT_H7:-0x127998}     # head3xx7: Compiler__initStaticLocals 0x129bc8 - _gldCreateContext 0x2230
run() { # tag image anchor init mode [drop]
  DYLD_FORCE_FLAT_NAMESPACE=1 ./atlog "$2" "$3" "$4" "$5" ${6:-} > "$OUT/$1.log" 2> "$OUT/$1.err"; echo "$1 rc=$?" >> "$OUT/rc.txt"; }
for mode in close exit; do
  run gld_stock_$mode  $STOCK_GLD $ANCH $INIT_STOCK $mode
  run gld_h7_$mode     $H7_GLD    $ANCH $INIT_H7    $mode
done
# CONTROL: head3xx7 with registration 57 swallowed must differ from stock
run gld_h7_close_drop57 $H7_GLD $ANCH $INIT_H7 close 57
for mode in close exit; do
  run va_stock_$mode $STOCK_VA _AVACreateRenderer - $mode ; run va_h7_$mode $H7_VA _AVACreateRenderer - $mode
  run glp_stock_$mode $STOCK_GP _PPEmulatorCreate - $mode ; run glp_h7_$mode $H7_GP _PPEmulatorCreate - $mode
done
python3 atlog_compare.py "$OUT" > "$OUT/compare.txt" 2>&1; cat "$OUT/compare.txt"
