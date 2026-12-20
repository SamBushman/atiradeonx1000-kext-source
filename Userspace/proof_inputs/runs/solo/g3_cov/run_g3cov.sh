#!/bin/sh
# run_g3cov.sh - fork H: stock-side block coverage of the 4 G3 rz rows under spec glp_g3 (F, 6089dfd1); stock vs byte copy, 150 trials, FNFUZZ_ARENA_KB=512, DepthTest ret v->i as F's runs
ulimit -u 280; export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; P=$U/proof_h/gp/g3; O=$P/out; mkdir -p $O
F=$U/fnf_F; ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; SC=$F/d_ctl/stock_copy.dylib
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
export FNFUZZ_GRAPHSPEC=$P/glp_g3_spec.txt FNFUZZ_ARENA_KB=512
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next}{$4=$3; if($2=="_InterpreterRasterOpMachine_DepthTest")$7="i"; print}' $P/g3_rz.tsv > $P/sc_g3_rz.tsv
echo "$(date '+%b %d %H:%M:%S') pid=$$ g3 cov rz 150 trials (fork H, spec glp_g3)" >> $U/inflight.txt
FNFUZZ_COVBLOCKS=$P/g3_rz_blocks.tsv FNFUZZ_COVOUT=$O/g3_rz_hits.txt $F/fnfuzz_cov_pf $P/sc_g3_rz.tsv $ST $SC 150 > $O/g3_rz_cov.out 2> $O/g3_rz_cov.err
touch $O/g3_rz.done
