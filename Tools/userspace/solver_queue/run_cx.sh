#!/bin/sh
# fork H: real differential for SMT counterexample functions (no graph spec): sc, rot, real, 100 trials, per-row identity. usage: run_cx.sh LIST
cd $HOME/rung3/fnf_F || exit 1
BINP=${BINX:-$HOME/rung3/g181_g1/fnfuzz_stubfn_cov4}; BM=$(md5 -q $BINP); IM=$(md5 -q $HOME/rung3/us_d230ada0/sbs/libGLProgrammability.dylib)
export BIN=$BINP SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_regen
mkdir -p d_solver/out9
while IFS="	" read row addr typ nm cmd; do
  base=$(echo "$cmd" | sed 's#solver_run_d230.sh#solver_run_d230s.sh#; s# 20$# 100#')
  for M in sc rot real; do
    case $M in real) extra="";; *) extra=" $M";; esac
    eval "$base$extra" > d_solver/out9/$row.$M.digest 2>&1
    for e in out err tsv; do mv d_solver/out/$row.$M.$e d_solver/out9/$row.$M.$e 2>/dev/null; done
  done
  printf 'binary %s md5 %s\nimage us_d230ada0/sbs md5 %s\ntype %s\ncmd %s\n' "$BINP" "$BM" "$IM" "$typ" "$cmd" > d_solver/out9/$row.id
  echo "$row $typ sc=$(grep -ac '^DT' d_solver/out9/$row.sc.out) rot=$(grep -ac '^DT' d_solver/out9/$row.rot.out) real=$(grep -ac '^DT' d_solver/out9/$row.real.out)" >> d_solver/out9/progress.txt
done < "$1"
