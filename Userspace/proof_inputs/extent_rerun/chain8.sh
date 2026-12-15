#!/bin/sh
ulimit -u 280; PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; P=$U/proof_h; O=$P/out; HD=$U/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG_EVERY=20 FNFUZZ_LISTCTX=1
echo "$(date '+%b %d %H:%M:%S') pid=$$ bin=fnfuzz_cov ledger=$P/gld_ctx_agree2.tsv trials=150 out=$O/gld_ctx_cov2.out (fork H block coverage GLDriver gldptr_ctx AGREE rows, stock side only)" >> $U/inflight.txt
FNFUZZ_COVBLOCKS=$P/cov/gld_ctx_blocks2.tsv FNFUZZ_COVOUT=$O/gld_ctx_cov2_hits.txt FNFUZZ_TRIALLOG=$O/gld_ctx_cov2.trials $P/cov/fnfuzz_cov $P/gld_ctx_agree2.tsv $P/stockcopy_gld $HD 150 > $O/gld_ctx_cov2.out 2> $O/gld_ctx_cov2.err; echo $? > $O/gld_ctx_cov2.rc; touch $O/gld_ctx_cov2.done
