#!/bin/sh
# gld_rz_alone7.sh - fork H, Dec 15: true-extent coverage (300 trials, new seed offset) for the 7 gldptr_rz rows whose harness effect G proved by rerun alone; starts after gld_imp_more
ulimit -u 280; PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; P=$U/proof_h; O=$P/out; HD=$U/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed
while [ ! -f $O/gld_imp_more.done ]; do sleep 60; done
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG_EVERY=20 FNFUZZ_LISTCTX=1 FNFUZZ_SEEDOFF=2000
echo "$(date '+%b %d %H:%M:%S') pid=$$ bin=fnfuzz_cov ledger=$P/gld_rz_alone7.tsv trials=300 (fork H gldptr_rz rerun-alone rows true-extent coverage)" >> $U/inflight.txt
FNFUZZ_COVBLOCKS=$P/ext/gld_rz_blocks_true.tsv FNFUZZ_COVOUT=$O/gld_rz_alone7_hits.txt FNFUZZ_TRIALLOG=$O/gld_rz_alone7.trials $P/cov/fnfuzz_cov $P/gld_rz_alone7.tsv $P/stockcopy_gld $HD 300 > $O/gld_rz_alone7.out 2> $O/gld_rz_alone7.err; echo $? > $O/gld_rz_alone7.rc; touch $O/gld_rz_alone7.done
