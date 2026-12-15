#!/bin/sh
# gleng_ws_g324.sh IMG [CTRL] - whole-image GLEngine fnfuzz (flags of ~/rung3/gleng_wholeimage_sweep.sh), STOCK = the verified stock copy (md5 02f4a285, NOT the installed /System GLEngine, which is a rebuilt image),
# F344b, FNFUZZ_ALARM_US=3000000, TRIALLOG every 20, ulimit -u 280, own .err per stage, inflight line, 2 lanes. CTRL=ctl: only the two mandatory controls on plain27 @0,200.
IMG=${1:?img}; ulimit -u 280; U=$HOME/rung3; Z=$U/gleng_fz; I=$U/gleng_$IMG/gleng_link/GLEngine_rebuilt; O=$U/wi_g324/$IMG; mkdir -p $O; cd $Z
export PATH=/usr/local/opt/ld64/bin:/usr/local/bin:$PATH
STOCK=$Z/GLEngine_stockcopy
[ "`md5 -q $STOCK`" = 02f4a2854a95be1f2853baeb99ae22b3 ] || { echo "STOCK md5 wrong" ; exit 3; }
FZ=$U/fnf_F/fnfuzz_F344b
nm $I > $O/image.nm
for L in plain27 ctx30 imp3; do
  python3 gleng_ledger_retarget.py gl1ec1_${L}_n25.tsv $O/image.nm > $O/$L.tsv 2> $O/$L.retarget.err
  echo "$L rows: `grep -vc '^#' $O/$L.tsv`" >> $O/result.txt
done
st() { n=$1; l=$2; t=$3; f=$4; img=$5; shift 5
  echo "`date +%T` start $n" >> $O/result.txt
  ( env "$@" FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG=$O/trial_$n.log FNFUZZ_TRIALLOG_EVERY=20 $FZ $O/$l.tsv $STOCK $img $t $f > $O/$n.out 2> $O/$n.err; echo $? > $O/$n.rc ) &
  q=$!
  echo "$(date '+%b %d %H:%M:%S') pid=$q bin=fnfuzz_F344b ledger=$O/$l.tsv rows=$f trials=$t out=$O/$n.out err=$O/$n.err (g324 GLEngine whole-image $IMG stock=stockcopy)" >> $U/inflight.txt
  wait $q
  { echo "== $n rc=`cat $O/$n.rc` FATAL=`grep -c FATAL $O/$n.out` DIFFlines=`grep -c 'DIFF ' $O/$n.out`"; grep -E "^DIFF|differ|RESULT" $O/$n.out | tail -n 80; } >> $O/result.txt
  touch $O/$n.done
}
if [ "$2" = ctl ]; then
  [ -f $Z/GLEngine_stockcopy2 ] || cp $STOCK $Z/GLEngine_stockcopy2
  awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3; print; next} /^#/{print;next} {$4=$3; print}' $O/plain27.tsv | sed -n 1,200p > $O/ctl_same.tsv      # rebuilt col = stock col
  python3 - $O/plain27.tsv $O/ctl_rot.tsv <<'PY'
import sys
anc=[l for l in open(sys.argv[1]) if l.startswith('#anchor')]
rows=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if not l.startswith('#')][:200]
ad=[r[3] for r in rows]
with open(sys.argv[2],'w') as f:
    f.writelines(anc)
    for i,r in enumerate(rows):
        r[3]=ad[(i+1)%len(rows)]; f.write('\t'.join(r)+'\n')
PY
  ( env FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_ALARM_US=3000000 $FZ $O/ctl_same.tsv $STOCK $Z/GLEngine_stockcopy2 12 "" > $O/ctl_same.out 2> $O/ctl_same.err; echo $? > $O/ctl_same.rc ) &
  q1=$!; echo "$(date '+%b %d %H:%M:%S') pid=$q1 bin=fnfuzz_F344b ledger=$O/ctl_same.tsv trials=12 out=$O/ctl_same.out (g324 control stock-vs-stock)" >> $U/inflight.txt; wait $q1
  ( env FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_ALARM_US=3000000 $FZ $O/ctl_rot.tsv $STOCK $I 12 "" > $O/ctl_rot.out 2> $O/ctl_rot.err; echo $? > $O/ctl_rot.rc ) &
  q2=$!; echo "$(date '+%b %d %H:%M:%S') pid=$q2 bin=fnfuzz_F344b ledger=$O/ctl_rot.tsv trials=12 out=$O/ctl_rot.out (g324 control rotated rebuilt addrs)" >> $U/inflight.txt; wait $q2
  echo "ctl_same rc=`cat $O/ctl_same.rc` DIFF=`grep -c 'DIFF ' $O/ctl_same.out`; ctl_rot rc=`cat $O/ctl_rot.rc` DIFF=`grep -c 'DIFF ' $O/ctl_rot.out`" >> $O/result.txt
  exit 0
fi
( st plain27a plain27 12 @0,1337 $I FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1; st ctx30 ctx30 24 "" $I FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 ) &
( st plain27b plain27 12 @1337,1336 $I FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1; st imp3 imp3 200 "" $I FNFUZZ_INTERPOSE=1 ) &
wait
echo "`date +%T` ALL DONE" >> $O/result.txt
