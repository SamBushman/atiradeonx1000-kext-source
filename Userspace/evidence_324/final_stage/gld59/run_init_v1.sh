#!/bin/sh
# run_init_v1.sh (fork G, Dec 18): LoopInfo__init with e79dc/105594 stubbed identically (105594 -> fresh XT node), head/same/rot, coverage (id 31), 300 trials, waits for out_unhit/all.done (parent cap).
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_init; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; H=$U/swap_head/head/gld_ATIRadeonX1000GLDriver; B=$U/g181_g1/fnfuzz_stubfn_cov4
while [ ! -f $D/out_unhit/all.done ]; do sleep 30; done
$D/image_identity $S $H gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt; cp $S $O/stockcopy2; rm -f $O/covout_*.txt
for L in head same rot; do (head -1 gld59_$L.tsv; grep -a "LoopInfo__init" gld59_$L.tsv) > $O/i.$L.tsv; done
for L in head same rot; do case $L in same) I=$O/stockcopy2; ST="e79dc=e79dc:2,105594=105594:*XT";; *) I=$H; ST="e79dc=f9a00:2,105594=119550:*XT";; esac
  env FNFUZZ_STUBFN="$ST" FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_init_v1.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_COVBLOCKS=$D/cov/blocks.tsv FNFUZZ_COVOUT=$O/covout_$L.txt $B $O/i.$L.tsv $S $I 300 > $O/i.$L.out 2> $O/i.$L.err; echo $? > $O/i.$L.rc
done; touch $O/all.done
