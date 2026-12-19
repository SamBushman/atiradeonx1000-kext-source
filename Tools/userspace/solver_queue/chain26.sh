# fork H chain26 (chain25 + strengthened partner pass): out13 phase of chain24 re-run with a fixed dt() (chain24 dt printed "0\n0" on zero matches so every row was skipped); waits for chain24; ONE parent, own watchdog
cd $HOME/rung3/fnf_F
while ps -axww -o command | grep -q "[c]hain24.sh"; do sleep 30; done
sh watchdog_h.sh $$ > watchdog_h25.log 2>&1 &
WD=$!
. ./cmdlib.sh
dt() { _n=$(grep -ac '^DT' "$1" 2>/dev/null); echo ${_n:-0}; }
# --- out13 rows: real 100 trials, sc 0 DT, rot 0 DT (>=100 trials), no rotK already discriminating
export BINX=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov8; export BIN=$BINX SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_v8
[ "$(md5 -q $BIN)" = 41b72c5b728a69bdcf65c38ea0378ac5 ] || { echo WRONG BINARY > d_solver/INVALID24; exit 1; }
cat cmds_v9s.tsv cmds_long.tsv > d_solver/cmds_all13.tsv
: > d_solver/rotfix13.list
while IFS="	" read row addr typ nm cmd cls; do
  P=d_solver/out13/$row.$addr
  [ -f $P.real.out ] && [ -f $P.rot.out ] && [ -f $P.sc.out ] || continue
  [ "$(count_trials $P.real.out)" -ge 100 ] && [ "$(dt $P.real.out)" = 0 ] && [ "$(dt $P.sc.out)" = 0 ] && [ "$(dt $P.rot.out)" = 0 ] || continue
  ok=0; for K in 3 7 13; do [ -f $P.rot$K.out ] && [ "$(dt $P.rot$K.out)" -gt 0 ] && ok=1; done; [ $ok = 0 ] && echo "$row	$addr" >> d_solver/rotfix13.list
done < d_solver/cmds_all13.tsv
wc -l < d_solver/rotfix13.list > d_solver/rotfix13.count
while IFS="	" read row addr; do
  cmd=$(awk -F'\t' -v r="$row" -v a="$addr" '$1==r && $2==a{print $5}' d_solver/cmds_all13.tsv | head -1)
  for K in 3 7 13; do
    C=$(build_cmd "$cmd" 100 rot) || continue
    ROTK=$K eval "$C" > d_solver/out13/$row.$addr.rot$K.digest 2>&1
    for e in out err tsv; do mv d_solver/out/$row.rot.$e d_solver/out13/$row.$addr.rot$K.$e 2>/dev/null; done
    n=$(dt d_solver/out13/$row.$addr.rot$K.out); echo "$row $addr rot$K DT=$n AT=$(count_trials d_solver/out13/$row.$addr.rot$K.out)" >> d_solver/out13/rotfix_progress.txt
    [ "$n" -gt 0 ] && break
  done
  # strengthened partner rule (coordinator Dec 18): ROTK 3/7/13 failed -> partners with the most different stores/branches (partners.tsv: row addr typ P1,P2,P3 ...)
  if [ "${n:-0}" -le 0 ]; then
    PL=$(awk -F'\t' -v r="$row" -v a="$addr" '$1==r && $2==a{print $4}' d_solver/partners.tsv | tr ',' ' ')
    for PN in $PL; do
      C=$(build_cmd "$cmd" 100 rot) || continue
      ROTNAME=$PN eval "$C" > d_solver/out13/$row.$addr.rotP.digest 2>&1
      for e in out err tsv; do mv d_solver/out/$row.rot.$e d_solver/out13/$row.$addr.rotP.$e 2>/dev/null; done
      n=$(dt d_solver/out13/$row.$addr.rotP.out); echo "$row $addr rotP partner=$PN DT=$n AT=$(count_trials d_solver/out13/$row.$addr.rotP.out)" >> d_solver/out13/rotfix_progress.txt
      [ "$n" -gt 0 ] && break
    done
  fi
done < d_solver/rotfix13.list
kill $WD
