#!/bin/sh
# run_gp2.sh - fork H: coverage of the rows that became AGREE in F's dcc5256f tables; in-process, stock vs byte copy (anchor line rewritten too), 100 trials, seed offset 9000
ulimit -u 280; export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; P=$U/proof_h/gp; O=$P/out
F=$U/fnf_F; ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; SC=$F/d_ctl/stock_copy.dylib
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000 FNFUZZ_SEEDOFF=9000
for k in rz ctx imp; do
  if [ $k = imp ]; then export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$F/nargs_glprog.tsv; else unset FNFUZZ_NANMODE FNFUZZ_INTERPOSE FNFUZZ_IMPORT_NARGS; fi
  awk -F'\t' 'BEGIN{OFS="\t"}{$4=$3; print}' $P/agree2_$k.tsv > $P/sc2_$k.tsv
  echo "$(date '+%b %d %H:%M:%S') pid=$$ gp cov2 $k 100 trials (fork H glprog in-process coverage, new AGREE rows)" >> $U/inflight.txt
  FNFUZZ_COVBLOCKS=$P/ext/${k}2_blocks.tsv FNFUZZ_COVOUT=$O/${k}2_hits.txt $F/fnfuzz_cov_pf $P/sc2_$k.tsv $ST $SC 100 > $O/${k}2_cov.out 2> $O/${k}2_cov.err
  touch $O/${k}2.done
done
touch $O/all2.done
