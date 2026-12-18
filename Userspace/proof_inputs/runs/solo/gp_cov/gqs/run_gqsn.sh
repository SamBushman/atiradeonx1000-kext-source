#!/bin/sh
# run_gqsn.sh - fork H: getQualifierString with the argument spec 'n' (definite integer: 45% of trials are 0..16, so the 20-case jump table is reached); head differential + copy + rotated controls, 200 trials, in-process, seed offset 9000
ulimit -u 280; export PATH=/usr/local/bin:$PATH; U=$HOME/rung3; P=$U/proof_h/gp; O=$P/out/gqsn; mkdir -p $O
F=$U/fnf_F; ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; SC=$F/d_ctl/stock_copy.dylib; GB=$U/us_b7f2a7aa/sbs/libGLProgrammability.dylib
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000 FNFUZZ_SEEDOFF=9000
FNFUZZ_COVBLOCKS=$P/gqs_blocks.tsv FNFUZZ_COVOUT=$O/hits.txt $F/fnfuzz_cov_pf $P/gqsn.tsv $ST $GB 200 > $O/cov.out 2> $O/cov.err
$F/fnfuzz_cov_pf $P/gqs_samen.tsv $ST $SC 200 > $O/same.out 2> $O/same.err
$F/fnfuzz_cov_pf $P/gqs_rotn.tsv $ST $GB 200 > $O/rot.out 2> $O/rot.err
touch $O/done
