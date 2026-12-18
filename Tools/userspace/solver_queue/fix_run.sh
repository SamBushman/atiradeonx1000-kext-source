#!/bin/sh
# fork H: re-run failed controls. sc rows: stock-copy control with RADDR:=SADDR stubs (100 trials); rot rows: rotated control with ROTK=3,7,13 until it differs (100 trials). Output out6/<row>.<addr>.{sc2,rotK}.*
cd $HOME/rung3/fnf_F || exit 1
export BIN=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov3 SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_regen
sh gate.sh $(head -n1 cmds_fix_sc.tsv | cut -f1,2,3) "$(head -n1 cmds_fix_sc.tsv | cut -f5)" > d_solver/gate.log 2>&1 || exit 1
while IFS="	" read row addr typ nm cmd; do
  c2=$(echo "$cmd" | sed 's#FNFUZZ_BIN=[^ ]* ##; s#solver_run_d230.sh#solver_run_d230s.sh#; s# 20$# 100#')
  eval "$c2 sc" > d_solver/out6/$row.$addr.sc2.digest 2>&1
  for e in out err tsv; do mv d_solver/out/$row.sc.$e d_solver/out6/$row.$addr.sc2.$e 2>/dev/null; done
  echo "sc2 $row $addr DT=$(grep -ac '^DT' d_solver/out6/$row.$addr.sc2.out)" >> d_solver/out6/fix_progress.txt
done < cmds_fix_sc.tsv
while IFS="	" read row addr typ nm cmd; do
  c2=$(echo "$cmd" | sed 's#FNFUZZ_BIN=[^ ]* ##; s#solver_run_d230.sh#solver_run_d230s.sh#; s# 20$# 100#')
  for K in 3 7 13; do
    export ROTK=$K; eval "$c2 rot" > d_solver/out6/$row.$addr.rot$K.digest 2>&1
    for e in out err tsv; do mv d_solver/out/$row.rot.$e d_solver/out6/$row.$addr.rot$K.$e 2>/dev/null; done
    n=$(grep -ac '^DT' d_solver/out6/$row.$addr.rot$K.out); echo "rot$K $row $addr DT=$n" >> d_solver/out6/fix_progress.txt
    [ "$n" -gt 0 ] && break
  done
done < cmds_fix_rot.tsv
