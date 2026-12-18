#!/bin/sh
# run_nullthis_v1.sh (fork G, Dec 18): this==NULL branch of LoopHeader/LoopFooter deleting dtors (stock 1ce02c / 1ce0b8). FNFUZZ_MAPZERO only works with FNFUZZ_ONERUN (one forked trial per call), so each trial n of spec gld_nullthis_v1.spec is run on its own with page zero mapped;
# compares stock vs rebuilt (status/r3/digest) per trial for head and same-copy (byte copy of stock), coverage on (ids 37/39). Waits for a free parent slot (cap 3, checked twice).
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_nullthis; mkdir -p $O; cd $D; S=$U/proof_h/stockcopy_gld; H=$U/swap_head/head/gld_ATIRadeonX1000GLDriver; B=$U/g181_g1/fnfuzz_stubfn_cov9
cnt() { ps axww -o pid,ppid,command | grep -a "fnfuzz" | grep -v grep | grep -v "(fnfuzz" | awk '{print $1}' | while read p; do pp=$(ps -o ppid= -p $p | tr -d ' '); ps -o command= -p $pp | grep -aq "fnfuzz" || echo $p; done | wc -l | tr -d ' '; }
while :; do [ $(cnt) -lt 3 ] && { sleep 10; [ $(cnt) -lt 3 ] && break; }; sleep 30; done
$D/image_identity $S $H gldAllocVertexBuffer > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
md5 -q $B > $O/binary_md5.txt; cp $S $O/stockcopy2; rm -f $O/covout_*.txt
for L in head same rot; do (head -1 gld59_$L.tsv; grep -aE "__deleting_dtor" gld59_$L.tsv) > $O/n.$L.tsv; done
for V in 0 1; do for L in head same rot; do case $L in same) I=$O/stockcopy2; ST="ea270=ea270:$V";; *) I=$H; ST="ea270=fde40:$V";; esac
  for R in LoopHeader__deleting_dtor LoopFooter__deleting_dtor LoopRegister__deleting_dtor LoopIndexedSet__deleting_dtor LoopIndexedConstSet__deleting_dtor LoopIndexedInputSet__deleting_dtor LoopIndexedOutputSet__deleting_dtor; do n=0; while [ $n -lt 40 ]; do
    env DYLD_BIND_AT_LAUNCH=1 FNFUZZ_PAGE0DUMP=1 FNFUZZ_MAPZERO=0 FNFUZZ_ONERUN=1 FNFUZZ_ONE=S:$n FNFUZZ_STUBFN="$ST" FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_nullthis_v1.spec FNFUZZ_ALARM_US=3000000 FNFUZZ_COVBLOCKS=$D/cov/blocks.tsv FNFUZZ_COVOUT=$O/covout_$L.txt $B $O/n.$L.tsv $S $I 40 $R > $O/one.out 2>&1; rc=$?; { echo "T$n rc=$rc"; grep -a "PAGE0\|trial $n:" $O/one.out | sed "s/fault_pc.*//"; } >> $O/n.$V.$L.$R.txt
    n=$((n+1)); done; done; done; done
touch $O/all.done
