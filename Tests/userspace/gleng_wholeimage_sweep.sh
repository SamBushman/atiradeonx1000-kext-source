#!/bin/sh
# gleng_wholeimage_sweep.sh IMG   (run ON the G5, detached) - whole-image GLEngine fnfuzz, stock vs ~/rung3/gleng_IMG, every row of the three ledgers (Dec 7 final evaluation, #315 static code model).
# Ledgers gl1ec1_{plain27,ctx30,imp3}_n25.tsv retargeted to the image's nm by name (gleng_ledger_retarget.py). Harness fnfuzz_gs85 (as p315_fz.sh / g313_fz2.sh).
# Stages (flags as the regression runs recorded in Userspace/GLEngine/ppc/EVIDENCE_fnfuzz.md, run71/72): plain27 half a (@0,1337) and half b (@1337,1336), 12 trials, LISTCTX + FLOATARGS;
# ctx30 (615 rows) 24 trials, LISTCTX + FLOATARGS; imp3 (190 rows) 200 trials, INTERPOSE. Run the control image (gleng_g313d) and the candidate (gleng_p315b) with the same script and compare the DIFF name sets.
# Output ~/rung3/wi_dec07/IMG/ (stage .out files, <stage>.done markers, result.txt). Max 3 fuzz parents on the machine; crash logs rotated while it runs.
IMG=${1:?img}; U=$HOME/rung3; Z=$U/gleng_fz; I=$U/gleng_$IMG/gleng_link/GLEngine_rebuilt; O=$U/wi_dec07/$IMG; mkdir -p $O; cd $Z
export PATH=/usr/local/opt/ld64/bin:/usr/local/bin:$PATH
STOCK=/System/Library/Frameworks/OpenGL.framework/Resources/GLEngine.bundle/GLEngine
nm $I > $O/image.nm
( while :; do sh $Z/rotate_crashlogs.sh 20 wi_$IMG >> $O/rotate.log 2>&1; sleep 120; done ) &
RP=$!; echo $RP > $O/rotate.pid
for L in plain27 ctx30 imp3; do
  python3 gleng_ledger_retarget.py gl1ec1_${L}_n25.tsv $O/image.nm > $O/$L.tsv 2> $O/$L.retarget.err
  echo "$L rows: `grep -vc '^#' $O/$L.tsv`" >> $O/result.txt
done
st() { # NAME LEDGER TRIALS FILTER ENV...
  n=$1; l=$2; t=$3; f=$4; shift 4
  echo "`date +%H:%M:%S` start $n" >> $O/result.txt
  env "$@" ./fnfuzz_gs85 $O/$l.tsv $STOCK $I $t $f > $O/$n.out 2>&1
  { echo "== $n"; grep -E "^DIFF|differ|RESULT" $O/$n.out | tail -n 80; } >> $O/result.txt
  touch $O/$n.done
}
st plain27a plain27 12 @0,1337 FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1
st plain27b plain27 12 @1337,1336 FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1
st ctx30 ctx30 24 "" FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1
st imp3 imp3 200 "" FNFUZZ_INTERPOSE=1
echo "`date +%H:%M:%S` ALL DONE" >> $O/result.txt
kill $RP
