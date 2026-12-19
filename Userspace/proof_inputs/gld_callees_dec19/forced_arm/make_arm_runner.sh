#!/bin/sh
# make_arm_runner.sh IN_RUNNER OUT_RUNNER (fork F, Dec 19): turns any solver_run_gcall_<head>.sh into the ARM variant (ST_OVERRIDE: the stock image and its same-copy control come from
# $ARM_STOCK / $ARM_SC when set, e.g. shc_throw.dylib), exactly the edit solver_run_gcall_arm_h354.sh has over solver_run_gcall_h354.sh. Fails if the ST=/SC= line is not found.
IN=$1; OUT=$2
grep -q '^ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib;' "$IN" || { echo "no ST= line in $IN" >&2; exit 1; }
sed -e 's#^ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib;#ST=${ARM_STOCK:-/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib};#' \
    -e 's#SC=\$PWD/d_ctl/stock_copy.dylib#SC=${ARM_SC:-$PWD/d_ctl/stock_copy.dylib}#' "$IN" > "$OUT"
cmp -s "$IN" "$OUT" && { echo "no change made" >&2; exit 1; }; chmod +x "$OUT"; echo wrote $OUT
