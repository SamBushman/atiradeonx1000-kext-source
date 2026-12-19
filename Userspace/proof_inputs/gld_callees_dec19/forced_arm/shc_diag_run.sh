# fork F Dec 19: run ON THE G5 by H only. Usage: sh shc_diag_run.sh [TAGS...]  (default D1 first; run D3 T-sc T-real T-rot only if D1 came back normal)
cd $HOME/rung3/fnf_F || exit 1
ulimit -u 280
cp $HOME/rung3/fnf_F/d_solver/specs/solver_run_gcall_arm_h4cf.sh /dev/null 2>&1 || { echo "copy solver_run_gcall_arm_h4cf.sh into d_solver/specs first"; exit 1; }
D=d_h4_shc3; mkdir -p $D
TAGS=${*:-D1}
while IFS="	" read fn ad ty nm cmd tag note; do
  case " $TAGS " in *" $tag "*) ;; *) continue;; esac
  m=$(echo "$cmd" | awk '{print $NF}')
  echo "$(date +%H:%M:%S) $tag" >> $D/log
  sh -c "$cmd" < /dev/null > $D/$tag.digest 2>&1
  for e in out err tsv; do mv d_solver/out/_ShCompile.$m.$e $D/$tag.$e 2>/dev/null; done
done < shc_diag_cmds.tsv
echo "done $(date +%H:%M:%S)" >> $D/log
