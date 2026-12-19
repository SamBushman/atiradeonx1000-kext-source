#!/bin/sh
# make_ist_arm_images.sh (fork F, Dec 19): forced-arm images for initializeSymbolTable's two inline prefix tables. Run ON THE G5.
# Table 1 (97ba0d70, `lwz r0,0xc(r2)` at 97ba0d60, file offset 0x25d60): the preprocessor-failure message prefix. Table 2 (97ba0eac, `lwz r0,0xc(r2)` at 97ba0e9c, file offset 0x25e9c): the parse-failure prefix.
# The displacement low byte (offset +3) 0x0c = entry 3 (the only reached arm); patching it to 4*K selects entry K: K=1 -> arm +0x18, K=2 -> +0x24, K=4 -> +0x3c, K=5 -> +0x48 (table1: d88 d94 dac db8; table2: ec4 ed0 ee8 ef4).
ST=${1:-/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib}; OUT=${2:-$HOME/rung3/fnf_F/d_arm}; mkdir -p $OUT
for T in 1 2; do
  if [ $T = 1 ]; then SEEK=$((0x25d60 + 3)); else SEEK=$((0x25e9c + 3)); fi
  for K in 1 2 4 5; do
    B=$(printf '%03o' $((4*K)))
    for N in ist${T}_arm$K ist${T}_arm${K}_copy; do cp $ST $OUT/$N.dylib; printf "\\$B" | dd of=$OUT/$N.dylib bs=1 seek=$SEEK conv=notrunc 2>/dev/null; done
    echo "T=$T K=$K: $(cmp -l $ST $OUT/ist${T}_arm$K.dylib | tr '\n' ' ') copy: $(cmp $OUT/ist${T}_arm$K.dylib $OUT/ist${T}_arm${K}_copy.dylib && echo identical)"
  done
done
