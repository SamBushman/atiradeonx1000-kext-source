#!/bin/sh
ulimit -u 280; PATH=/usr/local/bin:$PATH
U=$HOME/rung3; P=$U/proof_h; D=$P/dir300; O=$U/gleng_cand/dir300_g; mkdir -p $O
HD=$U/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_SEEDOFF=5000 FNFUZZ_LISTCTX=1
export FNFUZZ_COVBLOCKS=$P/ext/gld_rz_blocks_true.tsv FNFUZZ_COVOUT=/dev/null
for spec in "ffvp 18 296" "rgb 107 775"; do
 set -- $spec; nm=$1; idx=$2; tr=$3
 for side in S R; do
  printf 'set confirm off\nhandle SIGALRM nostop noprint pass\nrun\ninfo registers r1 r3 r4 r5 r6 r7 r8 r9 r10 pc lr\nx/2i $pc\ninfo mach-regions\nx/bx $r3+0x1868\nx/wx $r3+0x1864\nquit\n' > $O/g.cmd
  FNFUZZ_ONE=$side:$tr gdb -batch -x $O/g.cmd --args $P/cov/fnfuzz_cov $D/gld_rz.tsv $P/stockcopy_gld $HD 1000 @$idx,1 > $O/${nm}_$side.txt 2>&1 &
  PP=$!; n=0; while kill -0 $PP 2>/dev/null && [ $n -lt 90 ]; do sleep 1; n=$((n+1)); done; kill $PP 2>/dev/null
 done
done
touch $O/done
