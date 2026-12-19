#!/bin/sh
# run_ffvp_cov_v1.sh (fork G, Dec 18): ffvpInitContextState (stock 9bd60 / head353 a5110; STREAM-changed vs bb5744bd: two data displacements, stored function pointers vec4/mat4StoreAtIndex) re-proved on 2f9b2c2f: head, same-copy (stock anchor), rot (partner Vector__insertAt), 150 trials, identity gate.
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_ffvp_cov; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; N=$U/gld_nne4ec8d07/gld_link/ATIRadeonX1000GLDriver_renamed; B=$U/g181_g1/fnfuzz_stubfn_cov10
$D/image_identity $S $N gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt; md5 -q $N > $O/image_md5.txt; cp $S $O/stockcopy2
A='#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b0e0\n'; AS='#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b1e0\n'
printf "$A"'109\tffvpInitContextState\t9bd60\ta5110\t160\tpnnn\ti\n103\tVector__insertAt\t1942d4\t1ab450\t160\tpnnn\ti\n' > $O/head.tsv
printf "$AS"'109\tffvpInitContextState\t9bd60\t9bd60\t160\tpnnn\ti\n103\tVector__insertAt\t1942d4\t1942d4\t160\tpnnn\ti\n' > $O/same.tsv
printf "$A"'109\tffvpInitContextState\t9bd60\t1ab450\t160\tpnnn\ti\n103\tVector__insertAt\t1942d4\ta5110\t160\tpnnn\ti\n' > $O/rot.tsv
for L in head; do case $L in same) I=$O/stockcopy2;; *) I=$N;; esac
  env FNFUZZ_COVBLOCKS=$D/cov/ffvp_blocks.tsv FNFUZZ_COVOUT=$O/covout.txt FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_ffvp_v1.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG=$O/$L.trials $B $O/$L.tsv $S $I 150 > $O/$L.out 2> $O/$L.err; echo $? > $O/$L.rc
done; touch $O/all.done
