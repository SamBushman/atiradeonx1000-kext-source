#!/bin/sh
# fork H preflight (coordinator Dec 18): 5-trial stock-copy control on one STACKPOKE row and one OUT row of cmds_v4.tsv on cov6; any DT, missing ledger, or a wrong binary -> d_solver/INVALID, exit 1.
cd $HOME/rung3/fnf_F || exit 1
. ./cmdlib.sh
BIN=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov6; export BIN SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_v4 O=d_solver/out
[ "$(md5 -q $BIN)" = 0e8a880deb619480305d0c54ea5c6ab2 ] || { echo "PREFLIGHT FAIL: wrong binary" > d_solver/INVALID; exit 1; }
for n in 1 11; do
  line=$(sed -n ${n}p cmds_v4.tsv); IFS="	" read row addr typ nm cmd cls <<L
$line
L
  c=$(build_cmd "$cmd" 5 sc) || { echo "PREFLIGHT FAIL: build_cmd" > d_solver/INVALID; exit 1; }
  eval "$c" > d_solver/preflight.$n.dig 2>&1
  nt=$(count_trials d_solver/out/$row.sc.out); [ "$nt" -ge 5 ] || { echo "PREFLIGHT FAIL: line $n $row sc produced $nt trial lines (<5)" > d_solver/INVALID; exit 1; }
  nd=$(grep -ac "^DT" d_solver/out/$row.sc.out 2>/dev/null); [ -f d_solver/out/$row.sc.tsv ] || nd=NOLEDGER
  echo "preflight line $n row $row sc DT=$nd trials=$nt" | tee -a d_solver/preflight.log
  [ "$nd" = 0 ] || { echo "PREFLIGHT FAIL: line $n $row stock-copy control DT=$nd" > d_solver/INVALID; exit 1; }
  for e in out err tsv; do rm -f d_solver/out/$row.sc.$e; done
done
rm -f d_solver/INVALID; echo PREFLIGHT OK
