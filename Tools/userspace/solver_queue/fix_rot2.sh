#!/bin/sh
# fork H: rerun rotated control with other partners for rows whose rot control did not differ. usage: fix_rot2.sh OUTDIR SPECDIR BIN LIST(rows: row<TAB>addr<TAB>typ<TAB>nm<TAB>cmd)
cd $HOME/rung3/fnf_F || exit 1
OD=$1; export SPECDIR=$2 BIN=$3
while IFS="	" read row addr typ nm cmd; do
  [ "$(grep -ac '^DT' d_solver/$OD/$row.$addr.rot.out)" = 0 ] || continue
  c2=$(echo "$cmd" | sed 's#FNFUZZ_BIN=[^ ]* ##; s#solver_run_d230.sh#solver_run_d230s.sh#; s# 20$# 100#')
  for K in 3 7 13 21; do
    export ROTK=$K; eval "$c2 rot" > d_solver/$OD/$row.$addr.rot$K.digest 2>&1
    for e in out err tsv; do mv d_solver/out/$row.rot.$e d_solver/$OD/$row.$addr.rot$K.$e 2>/dev/null; done
    n=$(grep -ac '^DT' d_solver/$OD/$row.$addr.rot$K.out); echo "rot$K $OD $row $addr DT=$n" >> d_solver/$OD/fix_progress.txt
    [ "$n" -gt 0 ] && break
  done
done < "$4"
