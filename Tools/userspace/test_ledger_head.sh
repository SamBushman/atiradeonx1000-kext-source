#!/bin/sh
# self-test of the head-identity rule (fork H, Dec 18, issue #353): declare a new libGLProgrammability head (scratch), mark one closed row CHANGED and one IDENTICAL: the strict count must NOT change (both stay closed under 'any image'), the 'closed with evidence on the current head' number must drop by exactly 1 (the changed row only), the changed row carries the 'CHANGED on the current head' note and the identical row the 'stream-identical' note; restoring the files restores everything.
cd "$(dirname "$0")/../.." || exit 1
T=$(mktemp -d); PI=Userspace/proof_inputs; cp $PI/head_identity.tsv $T/hi; cp $PI/head_stream_diff.tsv $T/hs
cnt() { python3 Tools/userspace/proof_ledger.py --out "$1" --scoreboard "$2" 2>&1 | sed -n 's/.*strict \([0-9]*\) +.*/\1/p' | tail -n 1; }
cur() { sed -n 's/.*\*\*Two numbers: [0-9]* closed (any image identity); \([0-9]*\) closed with evidence.*/\1/p' "$1" | head -n 1; }
A=$(cnt $T/base.tsv $T/base.md); CA=$(cur $T/base.md)
OLD=$(awk -F'\t' '$1=="libGLProgrammability"{print $2}' $PI/head_identity.tsv); NEW=ffffffffffffffffffffffffffffffff
F=$(awk -F'\t' '$1=="libGLProgrammability" && $6=="VERIFIED-DIFFERENTIAL" && $15 ~ /fbb8ab13/{print $2}' $T/base.tsv | head -n 2); CH=$(echo "$F" | sed -n 1p); ID=$(echo "$F" | sed -n 2p)
awk -F'\t' -v OFS='\t' -v n="$NEW" '$1=="libGLProgrammability"{$2=n} {print}' $T/hi > $PI/head_identity.tsv
printf 'libGLProgrammability\t%s\t%s\t%s\t1\nlibGLProgrammability\t%s\t%s\t%s\t0\n' "$OLD" "$NEW" "$CH" "$OLD" "$NEW" "$ID" >> $PI/head_stream_diff.tsv
B=$(cnt $T/test.tsv $T/test.md); CB=$(cur $T/test.md); N1=$(awk -F'\t' -v f="$CH" '$2==f' $T/test.tsv | grep -c "CHANGED on the current head"); N2=$(awk -F'\t' -v f="$ID" '$2==f' $T/test.tsv | grep -c "stream-identical on the current head")
cp $T/hi $PI/head_identity.tsv; cp $T/hs $PI/head_stream_diff.tsv; C=$(cnt $T/base2.tsv $T/base2.md); CC=$(cur $T/base2.md)
echo "changed=$CH identical=$ID strict $A -> $B -> $C; current-head number $CA -> $CB -> $CC; notes $N1/$N2"
rm -rf "$T"
[ "$B" = "$A" ] && [ "$C" = "$A" ] && [ "$CB" = $((CA-1)) ] && [ "$CC" = "$CA" ] && [ "$N1" -ge 1 ] && [ "$N2" -ge 1 ] && echo SELFTEST-PASS || { echo SELFTEST-FAIL; exit 1; }
