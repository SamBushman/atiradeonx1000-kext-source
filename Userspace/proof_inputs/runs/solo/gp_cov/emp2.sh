#!/bin/sh
ulimit -u 280; export PATH=/usr/local/bin:$PATH; U=$HOME/rung3; P=$U/proof_h/gp; F=$U/fnf_F
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; SC=$F/d_ctl/stock_copy.dylib
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000 FNFUZZ_SEEDOFF=9000
echo "$(date '+%b %d %H:%M:%S') pid=$$ gp control fixed anchor: 20 rz rows notrap + trap (fork H)" >> $U/inflight.txt
$F/fnfuzz_cov_pf $P/emp_sc_rz.tsv $ST $SC 100 > $P/out/emp2_rz.out 2> $P/out/emp2_rz.err
FNFUZZ_COVBLOCKS=$P/ext/rz_blocks.tsv FNFUZZ_COVOUT=$P/out/emp2t_hits.txt $F/fnfuzz_cov_pf $P/emp_sc_rz.tsv $ST $SC 100 > $P/out/emp2t_rz.out 2> $P/out/emp2t_rz.err
touch $P/out/emp2.done
