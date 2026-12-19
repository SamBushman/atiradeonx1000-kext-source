#!/bin/sh
# make_error_arm_images.sh (fork F, Dec 19): forced-arm images for TParseContext::error's 4 table arms. Run ON THE G5 (needs dd/printf/cmp only).
# Patches the single immediate byte of `lwz r0,8(r2)` at stock 97b9a818 (file offset 0x1f818 = 129048; word 0x80020008, last byte 0x08 = 4*table index 2) to 4*K for K=1,3,4,5
# => the bctr at 97b9a828 selects table entry K: K=1 -> 97b9a844 (WARNING:), K=3 -> 97b9a85c (INTERNAL ERROR:), K=4 -> 97b9a868 (UNIMPLEMENTED:), K=5 -> 97b9a874 (NOTE:).
# For each K two byte copies of the stock image are made: armK.dylib (the ST side) and armK_copy.dylib (the same-copy control image); both differ from stock in exactly that one byte (verified with cmp -l).
ST=${1:-/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib}; OUT=${2:-$HOME/rung3/fnf_F/d_arm}; mkdir -p $OUT
for K in 1 3 4 5; do
  B=$(printf '%03o' $((4*K)))
  for N in arm$K arm${K}_copy; do cp $ST $OUT/$N.dylib; printf "\\$B" | dd of=$OUT/$N.dylib bs=1 seek=129051 conv=notrunc 2>/dev/null; done
  echo "K=$K byte=$B: $(cmp -l $ST $OUT/arm$K.dylib | tr '\n' ' ')  copy: $(cmp $OUT/arm$K.dylib $OUT/arm${K}_copy.dylib && echo identical)"
done
