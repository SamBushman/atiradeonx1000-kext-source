#!/bin/sh
# run_d89.sh - fork H: stock-side block coverage under G's D08/D09 directed specs (one run per case, 20 trials each, imp mode, REALHEAP/ARENA 512/GMHEAP 200, STACKFILL2=0) with fnfuzz_gcov3 = fnfuzz-solo-mode 65818834 + H coverage patch; stock vs byte copy
ulimit -u 280; export PATH=/usr/local/bin:$PATH; U=$HOME/rung3; P=$U/proof_h/gp/d614; O=$P/out; mkdir -p $O
F=$U/fnf_F; ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; SC=$F/d_ctl/stock_copy.dylib; BIN=$U/proof_h/gp/gcall/fnfuzz_gcov3
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=0 FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
export FNFUZZ_GCALL_REALHEAP=1 FNFUZZ_ARENA_KB=512 FNFUZZ_GMHEAP_KB=200
export FNFUZZ_DATA=$U/proof_h/gp/gcall/run/data_g2sc.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next}{$4=$3; print}' $P/led_d06r_d2.tsv > $P/sc_d614.tsv
for s in $P/specs/spec_*.txt; do b=`basename $s .txt`; export FNFUZZ_GRAPHSPEC=$s
  echo "$(date '+%b %d %H:%M:%S') pid=$$ d614 cov $b 20 trials (fork H)" >> $U/inflight.txt
  FNFUZZ_COVBLOCKS=$P/d614_blocks.tsv FNFUZZ_COVOUT=$O/${b}_hits.txt $BIN $P/sc_d614.tsv $ST $SC 20 > $O/${b}_cov.out 2> $O/${b}_cov.err
done
touch $O/all.done
