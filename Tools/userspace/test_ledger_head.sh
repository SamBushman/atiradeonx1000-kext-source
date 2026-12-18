#!/bin/sh
# self-test of the head-identity rule (fork H, Dec 18, issue #353): on a scratch copy of head_identity/head_stream_diff, declare a new libGLProgrammability head, mark one closed row CHANGED and one IDENTICAL: the strict count must drop by exactly 1 (the changed row, state NOT-ESTABLISHED, note 'CHANGED on the current head'), the identical row stays closed with the 'stream-identical' note; restoring the files restores the count.
cd "$(dirname "$0")/../.." || exit 1
PI=Userspace/proof_inputs; cp $PI/head_identity.tsv /tmp/hi.bak; cp $PI/head_stream_diff.tsv /tmp/hs.bak; cp $PI/state_moves.tsv /tmp/sm.bak
cnt() { python3 Tools/userspace/proof_ledger.py --out "$1" --scoreboard /dev/null 2>&1 | sed -n 's/.*strict \([0-9]*\) +.*/\1/p' | tail -n 1; }
A=$(cnt /tmp/hl_base.tsv)
OLD=$(awk -F'\t' '$1=="libGLProgrammability"{print $2}' $PI/head_identity.tsv); NEW=ffffffffffffffffffffffffffffffff
F=$(awk -F'\t' '$1=="libGLProgrammability" && $6=="VERIFIED-DIFFERENTIAL" && $15 ~ /fbb8ab13/{print $2}' /tmp/hl_base.tsv | head -n 2); CH=$(echo "$F" | sed -n 1p); ID=$(echo "$F" | sed -n 2p)
awk -F'\t' -v OFS='\t' -v n="$NEW" '$1=="libGLProgrammability"{$2=n} {print}' /tmp/hi.bak > $PI/head_identity.tsv
printf 'libGLProgrammability\t%s\t%s\t%s\t1\nlibGLProgrammability\t%s\t%s\t%s\t0\n' "$OLD" "$NEW" "$CH" "$OLD" "$NEW" "$ID" >> $PI/head_stream_diff.tsv
printf 'libGLProgrammability\t%s\tVERIFIED-DIFFERENTIAL\tNOT-ESTABLISHED\tself-test scratch (head changed)\n' "$CH" >> $PI/state_moves.tsv
B=$(cnt /tmp/hl_test.tsv); N1=$(grep -c "CHANGED on the current head" /tmp/hl_test.tsv); N2=$(awk -F'\t' -v f="$ID" '$2==f' /tmp/hl_test.tsv | grep -c "stream-identical on the current head")
cp /tmp/hi.bak $PI/head_identity.tsv; cp /tmp/hs.bak $PI/head_stream_diff.tsv; cp /tmp/sm.bak $PI/state_moves.tsv; C=$(cnt /tmp/hl_base2.tsv)
echo "changed=$CH identical=$ID base $A, with new head $B (changed-notes $N1, identical-notes $N2), restored $C"
[ "$B" = $((A-1)) ] && [ "$C" = "$A" ] && [ "$N1" -ge 1 ] && [ "$N2" -ge 1 ] && echo SELFTEST-PASS || { echo SELFTEST-FAIL; exit 1; }
