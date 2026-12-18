#!/bin/sh
# self-test of the pairing_mispairs.tsv demotion rule (fork H, Dec 18): listing one closed gld59 row must lower the strict count by exactly 1 and add the 'head pairing found WRONG' note; removing it must restore the count.
cd "$(dirname "$0")/../.." || exit 1
F=Userspace/proof_inputs/pairing_mispairs.tsv; cp $F /tmp/mispair.bak
cnt() { python3 Tools/userspace/proof_ledger.py --out "$1" --scoreboard /dev/null 2>&1 | sed -n 's/.*strict \([0-9]*\) +.*/\1/p' | tail -1; }
A=$(cnt /dev/null); printf 'GLDriver\tLoopHeader__dtor\tselftest scratch mispair\n' >> $F
B=$(cnt /tmp/pl_selftest.tsv); N=$(grep -c "head pairing found WRONG" /tmp/pl_selftest.tsv); cp /tmp/mispair.bak $F; C=$(cnt /dev/null)
echo "base $A, with mispair $B (notes $N), restored $C"
[ "$B" = $((A-1)) ] && [ "$C" = "$A" ] && [ "$N" -ge 1 ] && echo SELFTEST-PASS || { echo SELFTEST-FAIL; exit 1; }
