#!/bin/sh
ulimit -u 280; PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; P=$U/proof_h; O=$P/out; ST=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; HD=$U/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed
[ -f $P/stockcopy_gld ] || cp $ST $P/stockcopy_gld
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG_EVERY=20
export FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$U/fnf_F/nargs_gld.tsv
echo "$(date '+%b %d %H:%M:%S') pid=$$ bin=fnfuzz_cov ledger=$P/gld_imp_real.tsv trials=150 out=$O/gld_imp_cov.out (fork H block coverage GLDriver gldptr_imp, stock side only)" >> $U/inflight.txt
FNFUZZ_COVBLOCKS=$P/cov/gld_imp_blocks.tsv FNFUZZ_COVOUT=$O/gld_imp_cov_hits.txt FNFUZZ_TRIALLOG=$O/gld_imp_cov.trials $P/cov/fnfuzz_cov $P/gld_imp_real.tsv $P/stockcopy_gld $HD 150 > $O/gld_imp_cov.out 2> $O/gld_imp_cov.err; echo $? > $O/gld_imp_cov.rc; touch $O/gld_imp_cov.done
