#!/bin/sh
# fork H pass 4: screen (5 stock-side trials, real+coverage) then, ONLY if the target block is hit and no DT, a 100-trial confirm: sc, rot, real (same binary/image). usage: run_all4.sh LIST [screen=5] [confirm=100]
cd $HOME/rung3/fnf_F || exit 1
SCR=${2:-5}; CONF=${3:-100}
mkdir -p d_solver/out10 d_solver/cov10 d_solver/out
BINP=${BINX:-$HOME/rung3/g181_g1/fnfuzz_stubfn_cov}; BM=$(md5 -q $BINP); IM=$(md5 -q $HOME/rung3/us_d230ada0/sbs/libGLProgrammability.dylib)
export BIN=$BINP
[ "$BM" = 0e8a880deb619480305d0c54ea5c6ab2 ] || { echo "WRONG BINARY md5 $BM (cov6 expected)" > d_solver/INVALID; exit 1; }
IFS_="$IFS"; IFS="	" read grow gaddr gtyp gnm gcmd gcls < "$1"; IFS="$IFS_"
. ./cmdlib.sh; NEMPTY=0
sh gate.sh "$grow" "$gaddr" "$gtyp" "$gcmd" > d_solver/gate.log 2>&1 || exit 1
n=0
while IFS="	" read row addr typ nm cmd cls; do
  [ -f d_solver/out10/$row.$addr.done ] && continue
  n=$((n+1))
  if [ $((n % 20)) = 1 ]; then for c in $HOME/Library/Logs/CrashReporter/*fuzz*.crash.log; do [ -f "$c" ] && [ $(wc -c < "$c") -gt 20000000 ] && mv "$c" "$c.old"; done; fi
  base="$cmd"; T0=$(date +%s)
  a=$(echo $addr | sed 's/s$//')
  export FNFUZZ_COVBLOCKS=$PWD/d_solver/cov/blocks_$typ.tsv FNFUZZ_COVOUT=$PWD/d_solver/cov10/$row.$addr.covout; rm -f $FNFUZZ_COVOUT
  SC=$(build_cmd "$base" $SCR) || { echo "BUILD_CMD FAIL row $row" > d_solver/INVALID; exit 1; }
  eval "$SC" > d_solver/out10/$row.$addr.screen.digest 2>&1
  for e in out err tsv; do mv d_solver/out/$row.real.$e d_solver/out10/$row.$addr.screen.$e 2>/dev/null; done
  unset FNFUZZ_COVBLOCKS FNFUZZ_COVOUT
  NT=$(count_trials d_solver/out10/$row.$addr.screen.out); DL=$(wc -c < d_solver/out10/$row.$addr.screen.digest 2>/dev/null || echo 0)
  if [ "${NT:-0}" -lt 1 ] || [ "${DL:-0}" -lt 3 ]; then NEMPTY=$((NEMPTY+1)); echo "EMPTY $row $addr trials=$NT digest_bytes=$DL" >> d_solver/out10/flags.txt
    if [ $n -le 3 ] || [ $NEMPTY -ge 3 ]; then echo "EMPTY-RUN: row $row trials=$NT digest_bytes=$DL (queue position $n, consecutive/total empties $NEMPTY) -- harness did not run" > d_solver/INVALID; exit 1; fi
  else NEMPTY=0; fi
  [ $n -le 3 ] && [ ! -s d_solver/cov10/$row.$addr.covout ] && { echo "NO-COVOUT: row $row (queue position $n)" > d_solver/INVALID; exit 1; }
  EL=$(( $(date +%s) - T0 )); [ $EL -lt 5 ] && echo "SHORT ${EL}s $row $addr trials=$NT" >> d_solver/out10/flags.txt
  hit=0; [ -f d_solver/cov10/$row.$addr.covout ] && awk -v a=$a '$NF==a{f=1} END{exit !f}' d_solver/cov10/$row.$addr.covout && hit=1
  ndt=$(grep -ac "^DT" d_solver/out10/$row.$addr.screen.out 2>/dev/null)
  echo "$row $addr hit=$hit dt=$ndt" >> d_solver/out10/progress.txt
  if [ $hit = 1 ] && [ "$ndt" = 0 ]; then
    for M in sc rot real; do
      case $M in real) extra=""; export FNFUZZ_COVBLOCKS=$PWD/d_solver/cov/blocks_$typ.tsv FNFUZZ_COVOUT=$PWD/d_solver/cov10/$row.$addr.confirm.covout; rm -f $FNFUZZ_COVOUT;; *) extra=" $M";; esac
      CC=$(build_cmd "$base" $CONF $M) || { echo "BUILD_CMD FAIL row $row $M" > d_solver/INVALID; exit 1; }
      eval "$CC" > d_solver/out10/$row.$addr.$M.digest 2>&1
      for e in out err tsv; do mv d_solver/out/$row.$M.$e d_solver/out10/$row.$addr.$M.$e 2>/dev/null; done
      unset FNFUZZ_COVBLOCKS FNFUZZ_COVOUT
    done
  fi
  printf 'binary %s md5 %s\nimage us_d230ada0/sbs (build of d230ada0; glprog md5 d485e1f5) md5 %s\nledger d_inproc/ip_glprogd230_%s/real.tsv\nspec %s\nscreen %s confirm %s\ncmd %s\n' "$BINP" "$BM" "$IM" "$typ" "$row.$addr" "$SCR" "$CONF" "$cmd" > d_solver/out10/$row.$addr.id
  : > d_solver/out10/$row.$addr.done
done < "$1"
