#!/bin/sh
# waits until fewer than 3 fnfuzz parents run (cap), then reruns the gld59 plain 50-row head run with FNFUZZ_LISTUNINF=1 (names of the uninformative rows) + same-copy + rot, binary cov4, 100 trials, identity gate.
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_plain_uninf; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; H=$U/swap_head/head/gld_ATIRadeonX1000GLDriver; B=$U/g181_g1/fnfuzz_stubfn_cov4
while :; do n=$(ps axww -o pid,ppid,command | grep -a "fnfuzz" | grep -v grep | grep -v "(fnfuzz" | awk '{print $1}' | while read p; do pp=$(ps -o ppid= -p $p); ps -o command= -p $pp | grep -aq fnfuzz || echo $p; done | wc -l); [ $n -lt 3 ] && break; sleep 60; done
$D/image_identity $S $H gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
cp $S $O/stockcopy2
env FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 $B gld59_head.tsv $S $H 100 > $O/head.out 2> $O/head.err
env FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 $B gld59_same.tsv $S $O/stockcopy2 100 > $O/same.out 2> $O/same.err
env FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 $B gld59_rot.tsv $S $H 100 > $O/rot.out 2> $O/rot.err
touch $O/all.done
