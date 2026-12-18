#!/bin/sh
# run_g1cov.sh KIND - fork H: stock-side block coverage of the G1 (_cpp) rows under spec glp_g1 (recipe: G, 3428fdb8 RECIPE_for_H.md); stock vs byte copy (data_glp2_b7sc.tsv), 150 trials
ulimit -u 280; export PATH=/usr/local/bin:$PATH; U=$HOME/rung3; P=$U/proof_h/gp/g1; G=$U/g181_g1; O=$P/out; mkdir -p $O
K=$1; F=$U/fnf_F; ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; SC=$F/d_ctl/stock_copy.dylib
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
export FNFUZZ_GRAPHSPEC=$G/glp_g1_spec.txt FNFUZZ_DATA=$G/data_glp2_b7sc.tsv
[ $K = imp ] && export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$F/nargs_glprog.tsv
echo "$(date '+%b %d %H:%M:%S') pid=$$ g1 cov $K 150 trials (fork H, spec glp_g1)" >> $U/inflight.txt
FNFUZZ_COVBLOCKS=$P/cov_${K}_blocks.tsv FNFUZZ_COVOUT=$O/${K}_hits.txt $F/fnfuzz_cov_pf $P/cov_${K}_sc.tsv $ST $SC 150 > $O/${K}_cov.out 2> $O/${K}_cov.err
touch $O/$K.done
