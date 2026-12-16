#!/bin/sh
ulimit -u 280; PATH=/usr/local/bin:$PATH
U=$HOME/rung3; P=$U/proof_h; D=$P/dir300; O=$U/gleng_cand/dir300_g
HD=$U/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_SEEDOFF=5000 FNFUZZ_LISTCTX=1
export FNFUZZ_COVBLOCKS=$P/ext/gld_rz_blocks_true.tsv FNFUZZ_COVOUT=/dev/null
cd $O
FNFUZZ_ONERUN=1 FNFUZZ_ONE=S:775 FNFUZZ_MAPZERO=01d6b410 $P/cov/fnfuzz_cov $D/gld_rz.tsv $P/stockcopy_gld $HD 1000 @107,1 > rgb_mapzero2.txt 2>&1
# the same page mapped and then also the stock-side result with another wild page for comparison: where are the images?
FNFUZZ_ONERUN=1 FNFUZZ_ONE=S:775 FNFUZZ_MAPZERO=01d6b410 $P/cov/fnfuzz_cov $O/gld_rz_same.tsv $P/stockcopy_gld $P/stockcopy_glX 1000 @107,1 > rgb_ctl_mapzero2.txt 2>&1
touch mz_done
