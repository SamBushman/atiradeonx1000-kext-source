#!/bin/sh
# fork H pass 4: screen (5 stock-side trials, real+coverage) then, ONLY if the target block is hit and no DT, a 100-trial confirm: sc, rot, real (same binary/image). usage: run_all4.sh LIST [screen=5] [confirm=100]
cd $HOME/rung3/fnf_F || exit 1
SCR=${2:-5}; CONF=${3:-100}
mkdir -p d_solver/out10 d_solver/cov10 d_solver/out
BINP=${BINX:-$HOME/rung3/g181_g1/fnfuzz_stubfn_cov}; BM=$(md5 -q $BINP); IM=$(md5 -q $HOME/rung3/us_d230ada0/sbs/libGLProgrammability.dylib)
export BIN=$BINP
[ "$BM" = 0e8a880deb619480305d0c54ea5c6ab2 ] || { echo "WRONG BINARY md5 $BM (cov6 expected)" > d_solver/INVALID; exit 1; }
IFS_="$IFS"; IFS="	" read grow gaddr gtyp gnm gcmd < "$1"; IFS="$IFS_"
sh gate.sh "$grow" "$gaddr" "$gtyp" "$gcmd" > d_solver/gate.log 2>&1 || exit 1
n=0
while IFS="	" read row addr typ nm cmd; do
  [ -f d_solver/out10/$row.$addr.done ] && continue
  n=$((n+1))
  if [ $((n % 20)) = 1 ]; then for c in $HOME/Library/Logs/CrashReporter/*fuzz*.crash.log; do [ -f "$c" ] && [ $(wc -c < "$c") -gt 20000000 ] && mv "$c" "$c.old"; done; fi
  base=$(echo "$cmd" | sed 's#FNFUZZ_BIN=[^ ]* ##; s#solver_run.sh#solver_run_d230s.sh#')
  a=$(echo $addr | sed 's/s$//')
  export FNFUZZ_COVBLOCKS=$PWD/d_solver/cov/blocks_$typ.tsv FNFUZZ_COVOUT=$PWD/d_solver/cov10/$row.$addr.covout; rm -f $FNFUZZ_COVOUT
  eval "$(echo "$base" | sed "s# 20\$# $SCR#")" > d_solver/out10/$row.$addr.screen.digest 2>&1
  for e in out err tsv; do mv d_solver/out/$row.real.$e d_solver/out10/$row.$addr.screen.$e 2>/dev/null; done
  unset FNFUZZ_COVBLOCKS FNFUZZ_COVOUT
  hit=0; [ -f d_solver/cov10/$row.$addr.covout ] && awk -v a=$a '$NF==a{f=1} END{exit !f}' d_solver/cov10/$row.$addr.covout && hit=1
  ndt=$(grep -ac "^DT" d_solver/out10/$row.$addr.screen.out 2>/dev/null)
  echo "$row $addr hit=$hit dt=$ndt" >> d_solver/out10/progress.txt
  if [ $hit = 1 ] && [ "$ndt" = 0 ]; then
    for M in sc rot real; do
      case $M in real) extra=""; export FNFUZZ_COVBLOCKS=$PWD/d_solver/cov/blocks_$typ.tsv FNFUZZ_COVOUT=$PWD/d_solver/cov10/$row.$addr.confirm.covout; rm -f $FNFUZZ_COVOUT;; *) extra=" $M";; esac
      eval "$(echo "$base" | sed "s# 20\$# $CONF#")$extra" > d_solver/out10/$row.$addr.$M.digest 2>&1
      for e in out err tsv; do mv d_solver/out/$row.$M.$e d_solver/out10/$row.$addr.$M.$e 2>/dev/null; done
      unset FNFUZZ_COVBLOCKS FNFUZZ_COVOUT
    done
  fi
  printf 'binary %s md5 %s\nimage us_d230ada0/sbs (build of d230ada0; glprog md5 d485e1f5) md5 %s\nledger d_inproc/ip_glprogd230_%s/real.tsv\nspec %s\nscreen %s confirm %s\ncmd %s\n' "$BINP" "$BM" "$IM" "$typ" "$row.$addr" "$SCR" "$CONF" "$cmd" > d_solver/out10/$row.$addr.id
  : > d_solver/out10/$row.$addr.done
done < "$1"
