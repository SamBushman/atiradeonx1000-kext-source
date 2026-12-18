#!/bin/sh
# run_unhit_v1.sh (fork G, Dec 18): ordinary-code unhit blocks of gld59 rows (Lane__remapValue, the 2 deleting dtors with NULL this under FNFUZZ_MAPZERO), head + same-copy + rot, with coverage (COVBLOCKS = cov/blocks.tsv, ids 17/37/39), 200 trials; waits for a free parent slot (cap 3).
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_unhit; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; H=$U/swap_head/head/gld_ATIRadeonX1000GLDriver; B=$U/g181_g1/fnfuzz_stubfn_cov4
while :; do n=$(ps axww -o pid,ppid,command | grep -a "fnfuzz" | grep -v grep | grep -v "(fnfuzz" | awk '{print $1}' | while read p; do pp=$(ps -o ppid= -p $p); ps -o command= -p $pp | grep -aq fnfuzz || echo $p; done | wc -l); [ $n -lt 3 ] && break; sleep 60; done
$D/image_identity $S $H gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt; cp $S $O/stockcopy2; rm -f $O/covout.txt
RE='Lane__remapValue|LoopHeader__deleting_dtor|LoopFooter__deleting_dtor|LoopHeader__verify'
for L in head same rot; do (head -1 gld59_$L.tsv; grep -aE "$RE" gld59_$L.tsv) > $O/u.$L.tsv; done
for V in 0 1 0x50001000; do for L in head same rot; do case $L in same) I=$O/stockcopy2; ST="ea270=ea270:$V,e84fc=e84fc:$V";; *) I=$H; ST="ea270=fde40:$V,e84fc=fa660:$V";; esac
  env FNFUZZ_MAPZERO=1 FNFUZZ_STUBFN="$ST" FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_unhit_v1.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_COVBLOCKS=$D/cov/blocks.tsv FNFUZZ_COVOUT=$O/covout_$L.txt $B $O/u.$L.tsv $S $I 200 > $O/u.$V.$L.out 2> $O/u.$V.$L.err; echo $? > $O/u.$V.$L.rc
done; done; touch $O/all.done
