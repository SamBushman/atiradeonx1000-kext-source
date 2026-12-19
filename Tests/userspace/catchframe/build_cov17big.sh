#!/bin/sh
# build_cov17big.sh (fork F, Dec 19) -- run ON THE G5 (compile only, a few seconds). Builds the arena-cap-raised harness from fnfuzz_stubfn_cov17big.c.
# The exact cov17 flag list is not recorded (README: `gcc-7 -std=gnu99 -O1 -w ... -ldl`), so FIRST rebuild the unpatched cov17 source with the same line and compare to the shipped
# binary's md5 (ee04cc8d6f6e277be80207654d45fd22). If they differ, the flags are not identical: adjust FLAGS before trusting cov17big as "cov17 + only the arena cap".
# usage: sh build_cov17big.sh OUTDIR  (needs fnfuzz_stubfn_cov17.c and fnfuzz_stubfn_cov17big.c in this directory)
OUT=${1:-$HOME/rung3/g181_g1}; FLAGS="-std=gnu99 -O1 -w"; export PATH=/usr/local/opt/gcc7/bin:$PATH
CC=gcc-7
$CC $FLAGS fnfuzz_stubfn_cov17.c -o $OUT/fnfuzz_stubfn_cov17_rebuilt_check -ldl && md5 $OUT/fnfuzz_stubfn_cov17_rebuilt_check
echo "shipped cov17 md5 should be ee04cc8d6f6e277be80207654d45fd22 (equal only if the flags match; a different md5 may also come from the compiler's embedded paths)"
$CC $FLAGS fnfuzz_stubfn_cov17big.c -o $OUT/fnfuzz_stubfn_cov17big -ldl && md5 $OUT/fnfuzz_stubfn_cov17big && ls -l $OUT/fnfuzz_stubfn_cov17big
