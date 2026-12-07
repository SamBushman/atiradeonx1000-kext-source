#!/bin/sh
# gleng_wholeimage_gap.sh IMG   (run ON the G5) - the rows gleng_wholeimage_sweep.sh dropped: ledger rows named FUN_xxxxxxxx (plain27 19, ctx30 54, imp3 4; 72 distinct functions)
# were renamed by the naming rounds (Userspace/GLEngine/ppc/names_funcs_*.tsv: func, old, new), so retargeting by the old name found nothing in the new image's nm. Alias lines "ADDR T FUN_old"
# (address of the new name in the image) are appended to the nm, the ledgers retargeted again and only the FUN_ rows are fuzzed, same flags/trials as the sweep.
# Needs ~/rung3/wi_dec07/fun_map.tsv (old<TAB>new). Output ~/rung3/wi_dec07/IMG/gap_*.
IMG=${1:?img}; U=$HOME/rung3; Z=$U/gleng_fz; I=$U/gleng_$IMG/gleng_link/GLEngine_rebuilt; O=$U/wi_dec07/$IMG; cd $Z
export PATH=/usr/local/opt/ld64/bin:/usr/local/bin:$PATH
STOCK=/System/Library/Frameworks/OpenGL.framework/Resources/GLEngine.bundle/GLEngine
cp $O/image.nm $O/gap_image.nm
while IFS="	" read o nn; do a=`grep " $nn\$" $O/image.nm | head -n 1 | awk '{print $1}'`; [ -n "$a" ] && echo "$a T $o" >> $O/gap_image.nm; done < $U/wi_dec07/fun_map.tsv
for L in plain27 ctx30 imp3; do
  python3 gleng_ledger_retarget.py gl1ec1_${L}_n25.tsv $O/gap_image.nm > $O/gap_$L.full.tsv 2> $O/gap_$L.retarget.err
  { grep "^#" $O/gap_$L.full.tsv; grep -v "^#" $O/gap_$L.full.tsv | awk -F'\t' '$2 ~ /^FUN_/'; } > $O/gap_$L.tsv
  echo "gap $L rows: `grep -vc '^#' $O/gap_$L.tsv` (dropped: `grep -c dropped $O/gap_$L.retarget.err`)" >> $O/result.txt
done
st() { n=$1; l=$2; t=$3; shift 3
  echo "`date +%H:%M:%S` start $n" >> $O/result.txt
  env "$@" ./fnfuzz_gs85 $O/$l.tsv $STOCK $I $t > $O/$n.out 2>&1
  { echo "== $n"; grep -E "^DIFF|differ|RESULT" $O/$n.out | tail -n 80; } >> $O/result.txt; touch $O/$n.done; }
st gap_plain27 gap_plain27 12 FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1
st gap_ctx30 gap_ctx30 24 FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1
st gap_imp3 gap_imp3 200 FNFUZZ_INTERPOSE=1
echo "`date +%H:%M:%S` GAP DONE" >> $O/result.txt
