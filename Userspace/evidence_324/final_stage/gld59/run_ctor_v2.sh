#!/bin/sh
# run_ctor_v2.sh (fork G, Dec 18) on the G5 from ~/rung3/gld59: compositional (callee-stubbed) differential of the ctor class.
# 3 stub groups x 4 stub return values (0, 1, two non-zero arena pointers) x (head, same-copy, rot) controls, 100 trials; identity gate first.
# The same-copy control stubs the SAME stock address in both images (SADDR=SADDR); head and rot stub SADDR=HEADADDR.
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_ctor; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; H=$U/swap_head/head/gld_ATIRadeonX1000GLDriver; B=$U/g181_g1/fnfuzz_stubfn_cov2
$D/image_identity $S $H gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
cp $S $O/stockcopy2
run() { # name "stockaddr=headaddr" rows-regex
  n=$1; pr=$2; re=$3; sa=${pr%%=*}; ha=${pr#*=}
  (head -1 gld59_head.tsv; grep -aE "$re" gld59_head.tsv) > $O/$n.head.tsv
  (head -1 gld59_same.tsv; grep -aE "$re" gld59_same.tsv) > $O/$n.same.tsv
  (head -1 gld59_rot.tsv; grep -aE "$re" gld59_rot.tsv) > $O/$n.rot.tsv
  for V in 0 1 0x50001000 0x50004f40; do
    for L in head same rot; do case $L in same) I=$O/stockcopy2; ST="$sa=$sa:$V";; *) I=$H; ST="$sa=$ha:$V";; esac
      sh $U/gleng_fz/rotate_crashlogs.sh 2>/dev/null
      env FNFUZZ_STUBFN="$ST" FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_ctor_v2.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG=$O/$n.$V.$L.trials $B $O/$n.$L.tsv $S $I 100 > $O/$n.$V.$L.out 2> $O/$n.$V.$L.err; echo $? > $O/$n.$V.$L.rc
    done; done; }
run g1 "e9f00=fdb30" 'LoopFooter__ctor_eadd0|LoopFooter__ctor_eae98|LoopHeader__ctor_eaee8|LoopHeader__ctor_eafe4'
run g2 "10e368=122510" 'LaneInfo__ctor_10e7b8|LaneInfo__ctor_10e814'
run g3 "12379c=139330" 'LoopRegister__ctor_125fe8|LoopRegister__ctor_126034|LoopIndexed(Output|Const|Input)Set__ctor_12'
touch $O/all.done
