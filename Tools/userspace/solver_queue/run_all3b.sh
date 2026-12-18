#!/bin/sh
# fork H pass 3: ONE run per spec on fnfuzz_stubfn_cov (G, a94a4370, md5 5c8ee2f3...): controls (sc, rot) then real WITH stock-side block coverage (FNFUZZ_COVOUT); the spec's target block must appear in the covout of the real run.
cd $HOME/rung3/fnf_F || exit 1
mkdir -p d_solver/out3 d_solver/cov
BINP=${BINX:-$HOME/rung3/g181_g1/fnfuzz_stubfn_cov}; BM=$(md5 -q $BINP); IM=$(md5 -q $HOME/rung3/us_d230ada0/sbs/libGLProgrammability.dylib)
export BIN=$BINP
n=0
export BIN
IFS_="$IFS"; IFS="	" read grow gaddr gtyp gnm gcmd < "$1"; IFS="$IFS_"
sh gate.sh "$grow" "$gaddr" "$gtyp" "$gcmd" > d_solver/gate.log 2>&1 || exit 1
while IFS="	" read row addr typ nm cmd; do
  [ -f d_solver/out3/$row.$addr.done ] && continue
  n=$((n+1))
  if [ $((n % 20)) = 1 ]; then
    for c in $HOME/Library/Logs/CrashReporter/*fuzz*.crash.log; do [ -f "$c" ] && [ $(wc -c < "$c") -gt 20000000 ] && mv "$c" "$c.old"; done
  fi
  c2=$(echo "$cmd" | sed 's#FNFUZZ_BIN=[^ ]* ##; s#solver_run_d230.sh#solver_run_d230s.sh#')
  for M in sc rot real; do
    case $M in real) extra=""; export FNFUZZ_COVBLOCKS=$PWD/d_solver/cov/blocks_$typ.tsv FNFUZZ_COVOUT=$PWD/d_solver/cov/$row.$addr.covout; rm -f $FNFUZZ_COVOUT;; *) extra=" $M"; unset FNFUZZ_COVBLOCKS FNFUZZ_COVOUT;; esac
    eval "$c2$extra" > d_solver/out3/$row.$addr.$M.digest 2>&1
    for e in out err tsv; do mv d_solver/out/$row.$M.$e d_solver/out3/$row.$addr.$M.$e 2>/dev/null; done
  done
  unset FNFUZZ_COVBLOCKS FNFUZZ_COVOUT
  printf 'binary %s md5 %s\nimage us_d230ada0/sbs (install-name-distinct build of d230ada0; glprog md5 d485e1f5) md5 %s\nledger d_inproc/ip_glprogd230_%s/real.tsv\nspec %s\ncmd %s\n' "$BINP" "$BM" "$IM" "$typ" "$row.$addr" "$cmd" > d_solver/out3/$row.$addr.id
  : > d_solver/out3/$row.$addr.done
  echo "$row $addr" >> d_solver/out3/progress.txt
done < "$1"
