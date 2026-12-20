#!/bin/sh
# gld_readbackTextureLevel imp run, stock vs head3xx7 (fork F, Dec 19). Run on the G5 only when H says it is free. FZ = the fnfuzz binary H uses for GLDriver imp rows (graph spec + interpose).
# A.spec: 14 alternatives, no stub. B.spec: 3 alternatives that take the three gld_submitRing call sites; gld_submitRing is STUBBED to return 0 (stock a0f0, head3xx7 1a7d0) because the real ring needs a whole driver context.
# STACKFILL2=5a5a5a5a: D39 (stock leaves the 4th word of the _glgProcessPixels descriptor as stack garbage; head3xx7 zeroes it) -> expect `nondeterministic in the stock` (ND) / diffs on the trials that reach _glgProcessPixels; report them under D39.
cd $HOME/rung3/fnf_F
FZ=${FZ:-$PWD/fnfuzz_E4}; S=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; H=$HOME/rung3/gld_78b9ceda/gld_link/ATIRadeonX1000GLDriver_renamed
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_PROFILE=graph FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_gld.tsv
unset FNFUZZ_LISTCTX
FNFUZZ_GRAPHSPEC=$PWD/fr_gld_readback_A.spec $FZ led_gld_readback.tsv $S $H ${TRIALS:-200} > rb_A.out 2> rb_A.err
FNFUZZ_STUBFN=1a0f0=1a7d0:0 FNFUZZ_GRAPHSPEC=$PWD/fr_gld_readback_B.spec $FZ led_gld_readback.tsv $S $H ${TRIALS:-60} > rb_B.out 2> rb_B.err
grep -aE '^(DIFF|UNINF|ND|fnfuzz:|RESULT)' rb_A.out rb_B.out | cut -c1-300 | head -60
