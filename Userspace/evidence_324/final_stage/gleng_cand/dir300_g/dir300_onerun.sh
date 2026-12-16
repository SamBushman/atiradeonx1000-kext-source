#!/bin/sh
ulimit -u 280; PATH=/usr/local/bin:$PATH
U=$HOME/rung3; P=$U/proof_h; D=$P/dir300; O=$U/gleng_cand/dir300_g; mkdir -p $O
HD=$U/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_SEEDOFF=5000 FNFUZZ_LISTCTX=1
export FNFUZZ_COVBLOCKS=$P/ext/gld_rz_blocks_true.tsv FNFUZZ_COVOUT=/dev/null
C="$P/cov/fnfuzz_cov $D/gld_rz.tsv $P/stockcopy_gld $HD 1000"
cd $O
FNFUZZ_ONERUN=1 FNFUZZ_ONE=S:296 $P/cov/fnfuzz_cov $D/gld_rz.tsv $P/stockcopy_gld $HD 1000 @18,1 > ffvp_onerun.txt 2>&1
FNFUZZ_ONERUN=1 FNFUZZ_ONE=S:296 FNFUZZ_MAPZERO=02a7b58c $P/cov/fnfuzz_cov $D/gld_rz.tsv $P/stockcopy_gld $HD 1000 @18,1 > ffvp_onerun_mapzero.txt 2>&1
FNFUZZ_ONERUN=1 FNFUZZ_ONE=S:775 $P/cov/fnfuzz_cov $D/gld_rz.tsv $P/stockcopy_gld $HD 1000 @107,1 > rgb_onerun.txt 2>&1
touch onerun_done
