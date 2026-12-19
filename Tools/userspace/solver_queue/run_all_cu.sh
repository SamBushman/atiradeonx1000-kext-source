#!/bin/sh
# fork H (Dec 18): F's callee-unlock commands on head354 (us_b27c03f7 sbs, md5 e548fc14). One run per UNIQUE command (id = col7); screen N, then if covout non-empty and no DT: confirm M sc/rot/real. out_cu / cov_cu / INVALID_cu.
# usage: run_all_cu.sh LIST [screen=5] [confirm=100]    env: BINX (cov8), SPECDIR
cd $HOME/rung3/fnf_F || exit 1
SCR=${2:-5}; CONF=${3:-100}; OD=d_solver/out_cu; CD=d_solver/cov_cu
mkdir -p $OD $CD d_solver/out
BINP=${BINX:-$HOME/rung3/g181_g1/fnfuzz_stubfn_cov8}; BM=$(md5 -q $BINP); GBI=$HOME/rung3/us_b27c03f7/sbs/libGLProgrammability.dylib; IM=$(md5 -q $GBI)
export BIN=$BINP SPECDIR=${SPECDIR:-$HOME/rung3/fnf_F/d_solver/specs_cu}
[ "$BM" = 41b72c5b728a69bdcf65c38ea0378ac5 ] || { echo "WRONG BINARY md5 $BM (cov8 expected)" > d_solver/INVALID_cu; exit 1; }
[ "$IM" = e548fc14be7bbd536c97e0477bb6674a ] || { echo "WRONG IMAGE md5 $IM" > d_solver/INVALID_cu; exit 1; }
. ./cmdlib354.sh
n=0
while IFS="	" read row addr typ nm cmd cls id; do
  [ -f $OD/$id.done ] && continue
  n=$((n+1))
  if [ $((n % 10)) = 1 ]; then for c in $HOME/Library/Logs/CrashReporter/*fuzz*.crash.log; do [ -f "$c" ] && [ $(wc -c < "$c") -gt 20000000 ] && mv "$c" "$c.old"; done; fi
  T0=$(date +%s)
  export FNFUZZ_COVBLOCKS=$PWD/d_solver/cov/blocks_$typ.tsv FNFUZZ_COVOUT=$PWD/$CD/$id.covout; rm -f $FNFUZZ_COVOUT
  SC=$(build_cmd "$cmd" $SCR) || { echo "BUILD_CMD FAIL $id" > d_solver/INVALID_cu; exit 1; }
  eval "$SC" > $OD/$id.screen.digest 2>&1
  for e in out err tsv; do mv d_solver/out/$nm.real.$e $OD/$id.screen.$e 2>/dev/null; done
  unset FNFUZZ_COVBLOCKS FNFUZZ_COVOUT
  NT=$(count_trials $OD/$id.screen.out); ndt=$(grep -ac "^DT" $OD/$id.screen.out 2>/dev/null)
  hit=0; [ -s $CD/$id.covout ] && hit=1
  echo "$id trials=$NT hit=$hit dt=$ndt" >> $OD/progress.txt
  if [ $hit = 1 ] && [ "$ndt" = 0 ]; then
    for M in sc rot real; do
      case $M in real) extra=""; export FNFUZZ_COVBLOCKS=$PWD/d_solver/cov/blocks_$typ.tsv FNFUZZ_COVOUT=$PWD/$CD/$id.confirm.covout; rm -f $FNFUZZ_COVOUT;; esac
      CC=$(build_cmd "$cmd" $CONF $M) || { echo "BUILD_CMD FAIL $id $M" > d_solver/INVALID_cu; exit 1; }
      eval "$CC" > $OD/$id.$M.digest 2>&1
      for e in out err tsv; do mv d_solver/out/$nm.$M.$e $OD/$id.$M.$e 2>/dev/null; done
      unset FNFUZZ_COVBLOCKS FNFUZZ_COVOUT
    done
  fi
  printf 'binary %s md5 %s\nimage us_b27c03f7/sbs md5 %s\nledger d_inproc/ip_glprogh354_%s/real.tsv\nid %s\nscreen %s confirm %s\ncmd %s\n' "$BINP" "$BM" "$IM" "$typ" "$id" "$SCR" "$CONF" "$cmd" > $OD/$id.id
  : > $OD/$id.done
done < "$1"
