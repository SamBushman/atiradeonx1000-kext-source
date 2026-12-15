#!/bin/sh
# gld_imp_more.sh - fork H, Dec 15: true-extent coverage for the G NAMEID-AGREE GLDriver imp rows still uncovered (600 trials, new seed offset), after rz shard 1
ulimit -u 280; PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; P=$U/proof_h; O=$P/out; HD=$U/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed
while [ ! -f $O/gld_rz_cov1.done ]; do sleep 60; done
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG_EVERY=20 FNFUZZ_SEEDOFF=1000 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$U/fnf_F/nargs_gld.tsv
echo "$(date '+%b %d %H:%M:%S') pid=$$ bin=fnfuzz_cov ledger=$P/gld_imp_more.tsv trials=600 (fork H GLDriver imp NAMEID-AGREE rows true-extent coverage)" >> $U/inflight.txt
FNFUZZ_COVBLOCKS=$P/ext/gld_imp_blocks_true.tsv FNFUZZ_COVOUT=$O/gld_imp_more_hits.txt FNFUZZ_TRIALLOG=$O/gld_imp_more.trials $P/cov/fnfuzz_cov $P/gld_imp_more.tsv $P/stockcopy_gld $HD 600 > $O/gld_imp_more.out 2> $O/gld_imp_more.err; echo $? > $O/gld_imp_more.rc; touch $O/gld_imp_more.done
