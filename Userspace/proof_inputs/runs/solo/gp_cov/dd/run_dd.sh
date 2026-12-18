#!/bin/sh
# run_dd.sh TAG LED BLOCKS - fork H: stock-side coverage under G's directed D13 / D11-D12 specs (one run per case, 20 trials, imp mode, REALHEAP/ARENA 512/GMHEAP 200, STACKFILL2=0, gpoke spec) with fnfuzz_gcov3
ulimit -u 280; export PATH=/usr/local/bin:$PATH; U=$HOME/rung3; TAG=$1; LED=$2; BL=$3; P=$U/proof_h/gp/dd_$TAG; O=$P/out; mkdir -p $O
F=$U/fnf_F; ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; SC=$F/d_ctl/stock_copy.dylib; BIN=$U/proof_h/gp/gcall/fnfuzz_gcov3
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=0 FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$F/nargs_glprog.tsv FNFUZZ_GCALL_REALHEAP=1 FNFUZZ_ARENA_KB=512 FNFUZZ_GMHEAP_KB=200
export FNFUZZ_DATA=$U/proof_h/gp/gcall/run/data_g2sc.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next}{$4=$3; print}' $P/$LED > $P/sc.tsv
for s in $P/specs/spec_*.txt; do b=`basename $s .txt`; export FNFUZZ_GRAPHSPEC=$s
  echo "$(date '+%b %d %H:%M:%S') pid=$$ dd $TAG $b 20 trials (fork H)" >> $U/inflight.txt
  FNFUZZ_COVBLOCKS=$P/$BL FNFUZZ_COVOUT=$O/${b}_hits.txt $BIN $P/sc.tsv $ST $SC 20 > $O/${b}_cov.out 2> $O/${b}_cov.err
done
touch $O/all.done
