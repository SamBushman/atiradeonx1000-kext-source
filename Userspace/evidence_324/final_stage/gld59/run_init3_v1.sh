#!/bin/sh
# run_init3_v1.sh (fork G, Dec 18): LoopInfo__init with the CORRECTED stub form 105594=119550:0:*XT (N=0 = every call). The v1/v2 runs wrote `105594=119550:*XT` (no N), which is the constant form and returned 0, so they never produced the register-source node (coverage 13/18 was a harness artifact). Spec gld_init_v2, cov8, head/same/rot, 300 trials, runs after out_nullthis (parent cap).
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_init3; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; H=$U/swap_head/head/gld_ATIRadeonX1000GLDriver; B=$U/g181_g1/fnfuzz_stubfn_cov8
while [ ! -f $D/out_nullthis/all.done ]; do sleep 30; done
$D/image_identity $S $H gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt; cp $S $O/stockcopy2; rm -f $O/covout_*.txt
for L in head same rot; do (head -1 gld59_$L.tsv; grep -a "LoopInfo__init" gld59_$L.tsv) > $O/i.$L.tsv; done
for L in head same rot; do case $L in same) I=$O/stockcopy2; ST="e79dc=e79dc:2,105594=105594:0:*XT";; *) I=$H; ST="e79dc=f9a00:2,105594=119550:0:*XT";; esac
  env FNFUZZ_STUBFN="$ST" FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_init_v2.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_COVBLOCKS=$D/cov/blocks.tsv FNFUZZ_COVOUT=$O/covout_$L.txt $B $O/i.$L.tsv $S $I 300 > $O/i.$L.out 2> $O/i.$L.err; echo $? > $O/i.$L.rc
done; touch $O/all.done
