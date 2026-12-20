#!/bin/sh
# warn_gate.sh <host> <log-on-host> [more logs...]  (issue #391 follow-up)  HARD BUILD GATE: gcc 4.0.1 compiles a call through an incompatible function-pointer type
# (e.g. `((void (*)())f)(...)` where f returns double) into __builtin_trap() and only prints "note: if this code is reached, the program will abort".  Any such note in the
# build log = a trap in the image: fail (exit 1).  Prints the per-log counts of the codegen-relevant diagnostics for the report (abort / non-compatible / incompatible / implicit declaration).
H=${1:?host}; shift; rc=0
for L in "$@"; do
  r=$(ssh $H "a=\$(grep -c 'will abort' $L 2>/dev/null); n=\$(grep -c 'non-compatible' $L 2>/dev/null); i=\$(grep -c 'incompatible' $L 2>/dev/null); m=\$(grep -c 'implicit declaration' $L 2>/dev/null); echo \"\$a \$n \$i \$m\"" </dev/null)
  set -- $r; echo "WARN_GATE $L abort=$1 non-compatible=$2 incompatible=$3 implicit=$4"
  [ "${1:-1}" = 0 ] || { echo "WARN_GATE FAILED: $1 call(s) compiled to a trap in $L:"; ssh $H "grep -B1 'will abort' $L | head -20" </dev/null; rc=1; }
done
exit $rc
