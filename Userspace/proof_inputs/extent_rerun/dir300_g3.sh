#!/bin/sh
# dir300_g3.sh - fork H, Dec 15: stock-copy + rotated controls on the same 1,000-trial inputs for the 3 GLDriver rz rows closed by the dir300 rz run
ulimit -u 280; export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; P=$U/proof_h; D=$P/dir300; O=$D/out; HD=$U/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG_EVERY=50 FNFUZZ_LISTCTX=1 FNFUZZ_SEEDOFF=5000
echo "$(date '+%b %d %H:%M:%S') pid=$$ dir300 g3 controls 1000 trials (fork H)" >> $U/inflight.txt
$P/cov/fnfuzz_cov $D/g3_same.tsv $P/stockcopy_gld $P/stockcopy_gld 1000 > $O/g3_same.out 2> $O/g3_same.err; echo $? > $O/g3_same.rc
$P/cov/fnfuzz_cov $D/g3_rot.tsv $P/stockcopy_gld $HD 1000 > $O/g3_rot.out 2> $O/g3_rot.err; echo $? > $O/g3_rot.rc
touch $O/g3.done
