#!/bin/sh
# run_gqsa.sh - fork H: getQualifierString cases 17,18,19 (random ints never reach them): fnfuzz_cov_pf2 with FNFUZZ_APATCHES=arg0 (hex 11,12,13), 20 trials each; differential + copy + rotated controls under the same arg
ulimit -u 280; export PATH=/usr/local/bin:$PATH; U=$HOME/rung3; P=$U/proof_h/gp; O=$P/out/gqsa; mkdir -p $O
F=$U/fnf_F; ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; SC=$F/d_ctl/stock_copy.dylib; GB=$U/us_b7f2a7aa/sbs/libGLProgrammability.dylib
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000 FNFUZZ_SEEDOFF=9000
for a in 11 12 13; do export FNFUZZ_APATCHES=$a
  FNFUZZ_COVBLOCKS=$P/gqs_blocks.tsv FNFUZZ_COVOUT=$O/hits_$a.txt $F/fnfuzz_cov_pf2 $P/gqsn.tsv $ST $GB 20 > $O/cov_$a.out 2> $O/cov_$a.err
  $F/fnfuzz_cov_pf2 $P/gqs_samen.tsv $ST $SC 20 > $O/same_$a.out 2> $O/same_$a.err
  $F/fnfuzz_cov_pf2 $P/gqs_rotn.tsv $ST $GB 20 > $O/rot_$a.out 2> $O/rot_$a.err
done
touch $O/done
