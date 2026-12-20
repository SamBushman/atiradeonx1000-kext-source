#!/bin/sh
# run_gpd.sh - fork H: directed patch rounds for glprog near-complete rows (per-trial patches relative to arg0), in-process; real (stock vs head), copy control, rotated control all under the SAME patch; 100 trials, seed offset 9000
ulimit -u 280; export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; P=$U/proof_h/gp; D=$P/pt; O=$D/out; mkdir -p $O
F=$U/fnf_F; ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; SC=$F/d_ctl/stock_copy.dylib; GB=$U/us_b7f2a7aa/sbs/libGLProgrammability.dylib
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000 FNFUZZ_SEEDOFF=9000
for t in ctx__PPStreamChunkCreateFromChunk_r0 imp__PPStreamChunkCreateFromChunk_r0 rz__RegisterIsMergeable_r0 rz__RegisterIsMergeable_r1; do
  b=${t%_r?}; k=${t%%_*}
  if [ $k = imp ]; then export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$F/nargs_glprog.tsv; else unset FNFUZZ_NANMODE FNFUZZ_INTERPOSE FNFUZZ_IMPORT_NARGS; fi
  export FNFUZZ_PATCHFILE=$D/$t.patch
  echo "$(date '+%b %d %H:%M:%S') pid=$$ gpd $t 100 trials (fork H directed glprog)" >> $U/inflight.txt
  FNFUZZ_COVBLOCKS=$P/ext/${k}_blocks.tsv FNFUZZ_COVOUT=$O/${t}_hits.txt $F/fnfuzz_cov_pf $D/$b.tsv $ST $GB 100 > $O/${t}_cov.out 2> $O/${t}_cov.err
  $F/fnfuzz_cov_pf $D/${b}_same.tsv $ST $SC 100 > $O/${t}_same.out 2> $O/${t}_same.err
  $F/fnfuzz_cov_pf $D/${b}_rot.tsv $ST $GB 100 > $O/${t}_rot.out 2> $O/${t}_rot.err
  touch $O/$t.done
done
touch $O/all.done
