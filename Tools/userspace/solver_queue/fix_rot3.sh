#!/bin/sh
# fork H: automatic rotated-control partner (least shared instruction words, has stores; chosen offline in rot_partners.tsv). 5-trial check first, 100-trial run only if it discriminates. usage: fix_rot3.sh OUTDIR SPECDIR BIN CMDLIST PARTNERS
cd $HOME/rung3/fnf_F || exit 1
OD=$1; export SPECDIR=$2 BIN=$3
while IFS="	" read row addr typ nm cmd; do
  [ "$(grep -ac '^DT' d_solver/$OD/$row.$addr.rot.out)" = 0 ] || continue
  parts=$(awk -F"\t" -v r=$row -v a=$addr '$1==r && $2==a{print $4}' $5 | tr ',' ' ')
  c5=$(echo "$cmd" | sed 's#FNFUZZ_BIN=[^ ]* ##; s#solver_run_d230.sh#solver_run_d230s.sh#; s# 20$# 5#')
  c100=$(echo "$cmd" | sed 's#FNFUZZ_BIN=[^ ]* ##; s#solver_run_d230.sh#solver_run_d230s.sh#; s# 20$# 100#')
  for P in $parts; do
    export ROTNAME=$P; eval "$c5 rot" > /dev/null 2>&1
    n5=$(grep -ac '^DT' d_solver/out/$row.rot.out); rm -f d_solver/out/$row.rot.out d_solver/out/$row.rot.err d_solver/out/$row.rot.tsv
    echo "rotP-check $OD $row $addr partner=$P DT5=$n5" >> d_solver/$OD/fix_progress.txt
    [ "$n5" -gt 0 ] || continue
    eval "$c100 rot" > d_solver/$OD/$row.$addr.rotP.digest 2>&1
    for e in out err tsv; do mv d_solver/out/$row.rot.$e d_solver/$OD/$row.$addr.rotP.$e 2>/dev/null; done
    echo "rotP $OD $row $addr partner=$P DT=$(grep -ac '^DT' d_solver/$OD/$row.$addr.rotP.out)" >> d_solver/$OD/fix_progress.txt
    echo $P > d_solver/$OD/$row.$addr.rotP.partner; break
  done
done < "$4"
