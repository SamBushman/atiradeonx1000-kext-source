#!/bin/sh
# run_cov_v1.sh (fork G, Dec 18): stock-side basic-block coverage of the gld59 rows: the SAME runs as the differential (plain 50-row run; ctor g1/g2/g3 x 4 stub values; dtor x 4 values) with the coverage binary
# (fnfuzz_stubfn_cov4, FNFUZZ_COVBLOCKS=cov/blocks.tsv from proof_cov.py blocks on the TRUE extent, COVOUT appended): the union is merged by proof_cov.py merge. Head image only (blocks are stock addresses). Waits for the vreg run.
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_cov; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; H=$U/swap_head/head/gld_ATIRadeonX1000GLDriver; B=$U/g181_g1/fnfuzz_stubfn_cov4
while [ ! -f $D/out_vreg/all.done ]; do sleep 30; done
$D/image_identity $S $H gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt; md5 -q $S > $O/stock_md5.txt; md5 -q $H > $O/head_md5.txt
export FNFUZZ_COVBLOCKS=$D/cov/blocks.tsv FNFUZZ_COVOUT=$O/covout.txt FNFUZZ_ALARM_US=3000000
rm -f $O/covout.txt
cr() { sh $U/gleng_fz/rotate_crashlogs.sh 2>/dev/null; }
cr; env $B gld59_head.tsv $S $H 100 > $O/plain.out 2> $O/plain.err; echo $? > $O/plain.rc
for V in 0 1 0x50001000 0x50004f40; do
  for g in 1:"e9f00=fdb30" 2:"10e368=122510" 3:"12379c=139330"; do n=${g%%:*}; p=${g#*:}; cr
    env FNFUZZ_STUBFN="$p:$V" FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_ctor_v2.spec FNFUZZ_LISTUNINF=1 $B out_ctor/g$n.head.tsv $S $H 100 > $O/c$n.$V.out 2> $O/c$n.$V.err; done
  cr; env FNFUZZ_STUBFN="ea270=fde40:$V" FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_dtor_v1.spec FNFUZZ_LISTUNINF=1 $B out_dtor/d.head.tsv $S $H 100 > $O/d.$V.out 2> $O/d.$V.err
done
touch $O/all.done
