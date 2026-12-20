#!/bin/sh
# run_gqs.sh - fork H: getQualifierString (jump table, index = arg0 <= 0x13): directed arg0 = 0..19 via FNFUZZ_APATCHES; head differential + stock-copy + rotated control under the same arg; 10 trials each, in-process, seed offset 9000
ulimit -u 280; export PATH=/usr/local/bin:$PATH; U=$HOME/rung3; P=$U/proof_h/gp; O=$P/out/gqs; mkdir -p $O
F=$U/fnf_F; ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; SC=$F/d_ctl/stock_copy.dylib; GB=$U/us_b7f2a7aa/sbs/libGLProgrammability.dylib
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000 FNFUZZ_SEEDOFF=9000
echo "$(date '+%b %d %H:%M:%S') pid=$$ gqs directed arg0 0..19 (fork H)" >> $U/inflight.txt
k=0
while [ $k -le 19 ]; do
  export FNFUZZ_APATCHES=$(printf '%x' $k)
  FNFUZZ_COVBLOCKS=$P/gqs_blocks.tsv FNFUZZ_COVOUT=$O/hits_$k.txt $F/fnfuzz_cov_pf $P/gqs.tsv $ST $GB 10 > $O/cov_$k.out 2> $O/cov_$k.err
  $F/fnfuzz_cov_pf $P/gqs_same.tsv $ST $SC 10 > $O/same_$k.out 2> $O/same_$k.err
  $F/fnfuzz_cov_pf $P/gqs_rot.tsv $ST $GB 10 > $O/rot_$k.out 2> $O/rot_$k.err
  k=$((k+1))
done
touch $O/done
