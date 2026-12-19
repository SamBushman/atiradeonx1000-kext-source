#!/bin/sh
# run_nn_rerun_v1.sh (fork G, Dec 18, #353 head353): re-run of the gld59 differential evidence on the NULL-test image nne4ec8d07 (md5 2f9b2c2f...) instead of bb5744bd:
# plain 50-row run (head/same/rot), ctor groups g1/g2/g3 x 4 stub values, dtor group x 4 values (each head/same/rot), same specs/trials as the bb5744bd runs.
# Row/stub addresses are re-mapped by SYMBOL NAME (nm of both images, bb5744bd -> nne4ec8d07); the same-copy control keeps the stock address in both columns, rot uses the mapped partner address. Identity gate first.
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_nn_rerun; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; H=$U/swap_head/head/gld_ATIRadeonX1000GLDriver; N=$U/gld_nne4ec8d07/gld_link/ATIRadeonX1000GLDriver_renamed; B=$U/g181_g1/fnfuzz_stubfn_cov10
$D/image_identity $S $N gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt; md5 -q $N > $O/image_md5.txt; cp $S $O/stockcopy2
# row addresses were re-mapped locally by SYMBOL NAME via the nn image's per-part objects (lbl_X offsets + part base from a named symbol): h353/plain.{head,same,rot}.tsv; stub addresses below from the same map
# resume mode: head/rot runs with an .rc are kept; the same-copy runs are always redone (the first pass used the nn anchor in same.tsv: invalid)
rm -f $O/plain.same.* $O/g?.*.same.* $O/d.*.same.*
cp $D/nn_rerun_in/plain.head.tsv $D/nn_rerun_in/plain.same.tsv $D/nn_rerun_in/plain.rot.tsv $O/
mapaddr() { case $1 in fdb30) echo fd400;; 122510) echo 121e30;; 139330) echo 138c80;; fde40) echo fd710;; esac; }
remap() { awk -F'\t' 'BEGIN{OFS="\t"} NR==FNR{m[$3]=$4; next} /^#anchor/{print; next} {print}' $O/plain.head.tsv $1; }
for L in head same rot; do [ "$L" != same ] && [ -f $O/plain.$L.rc ] && continue; case $L in same) I=$O/stockcopy2;; *) I=$N;; esac
  sh $U/gleng_fz/rotate_crashlogs.sh 2>/dev/null
  env FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG=$O/plain.$L.trials $B $O/plain.$L.tsv $S $I 100 > $O/plain.$L.out 2> $O/plain.$L.err; echo $? > $O/plain.$L.rc
done
run() { n=$1; sa=$2; hb=$3; re=$4; ha=`mapaddr $hb`; echo "$n stub $sa=$hb -> nn $ha" >> $O/stubs.txt
  for L in head same rot; do (head -1 $O/plain.$L.tsv; grep -aE "$re" $O/plain.$L.tsv) > $O/$n.$L.tsv; done
  for V in 0 1 0x50001000 0x50004f40; do for L in head same rot; do [ "$L" != same ] && [ -f $O/$n.$V.$L.rc ] && continue; case $L in same) I=$O/stockcopy2; ST="$sa=$sa:$V";; *) I=$N; ST="$sa=$ha:$V";; esac
    sh $U/gleng_fz/rotate_crashlogs.sh 2>/dev/null
    env FNFUZZ_STUBFN="$ST" FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/$SPEC FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG=$O/$n.$V.$L.trials $B $O/$n.$L.tsv $S $I 100 > $O/$n.$V.$L.out 2> $O/$n.$V.$L.err; echo $? > $O/$n.$V.$L.rc
  done; done; }
SPEC=gld_ctor_v2.spec
run g1 e9f00 fdb30 'LoopFooter__ctor_eadd0|LoopFooter__ctor_eae98|LoopHeader__ctor_eaee8|LoopHeader__ctor_eafe4'
run g2 10e368 122510 'LaneInfo__ctor_10e7b8|LaneInfo__ctor_10e814'
run g3 12379c 139330 'LoopRegister__ctor_125fe8|LoopRegister__ctor_126034|LoopIndexed(Output|Const|Input)Set__ctor_12'
SPEC=gld_dtor_v1.spec
run d ea270 fde40 'dtor'
touch $O/all.done
