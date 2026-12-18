#!/bin/sh
# run_init2_v1.sh: debug of LoopInfo__init coverage (unhit 12baec..): XT +0x15c forced to byte 1 (spec gld_init_v2.spec); head only, coverage, 100 trials; after out_nullthis.
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_init2; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; H=$U/swap_head/head/gld_ATIRadeonX1000GLDriver; B=$U/g181_g1/fnfuzz_stubfn_cov5
while [ ! -f $D/out_nullthis/all.done ]; do sleep 20; done
rm -f $O/covout.txt
env FNFUZZ_STUBFN="e79dc=f9a00:2,105594=119550:*XT" FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_init_v2.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_COVBLOCKS=$D/cov/blocks.tsv FNFUZZ_COVOUT=$O/covout.txt $B out_init/i.head.tsv $S $H 100 > $O/i.head.out 2> $O/i.head.err
touch $O/all.done
