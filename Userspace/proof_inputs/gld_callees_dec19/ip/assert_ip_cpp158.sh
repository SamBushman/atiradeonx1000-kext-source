#!/bin/sh
# usage: assert_ip_cpp158.sh ERRFILE   (stderr of the ip_assert row run with FNFUZZ_WATCHDUMP=1)
# PASS iff the stock watch word is 0 and the rebuilt watch word is exactly 0x6e (110): _cpp+0x158, the GLSL-version word only the rebuilt 0x160-byte struct has (#12)
S=$(grep -a "\[S watch0+0 raw" "$1" | head -1 | sed 's/.*raw \([0-9a-f]*\).*/\1/'); R=$(grep -a "\[R watch0+0 raw" "$1" | head -1 | sed 's/.*raw \([0-9a-f]*\).*/\1/')
echo "stock=$S rebuilt=$R"; [ "$S" = "00000000" ] && [ "$R" = "0000006e" ] && echo PASS || { echo FAIL; exit 1; }
