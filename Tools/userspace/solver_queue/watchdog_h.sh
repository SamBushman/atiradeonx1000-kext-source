#!/bin/sh
# fork H watchdog (adapted from fork G's watchdog.sh, which the coordinator told me to reuse). Scope: ONLY fnfuzz processes that are direct children of MY runner script (sh .../solver_run_d230s.sh); other agents' fnfuzz processes are never touched.
# Every 15 s: kill by PID such a child if (a) it has >=90 s CPU or (b) its CPU time has not advanced for 4 consecutive checks (60 s; the 12:11 _LookUpAddStringHash rot hang slept at 0.23 s CPU). Each kill is logged to d_solver/killed.log with the row and the last trial printed; a killed row's results never count as evidence.
D=$HOME/rung3/fnf_F/d_solver; L=$D/killed.log; S=$D/watchdog.state; : >> $S
while :; do
  ps -axww -o pid,ppid,time,command > $D/watchdog.ps
  awk '/solver_run_d230s\.sh/ && !/awk/ {print $1}' $D/watchdog.ps > $D/watchdog.mine
  while read pid ppid cpu cmd; do
    grep -q "^$ppid\$" $D/watchdog.mine || continue
    case "$cmd" in */fnfuzz_stubfn*) ;; *) continue;; esac
    secs=$(echo $cpu | awk -F'[:.]' '{print $1*60+$2}')
    prev=$(awk -v p=$pid '$1==p{print $2" "$3}' $S)
    if [ -z "$prev" ]; then echo "$pid $secs 0" >> $S; continue; fi
    pc=$(echo $prev | cut -d" " -f1); n=$(echo $prev | cut -d" " -f2)
    if [ "$secs" = "$pc" ]; then n=$((n+1)); else n=0; fi
    grep -v "^$pid " $S > $S.t; echo "$pid $secs $n" >> $S.t; mv $S.t $S
    why=""; [ $secs -ge 90 ] && why="cpu>=90s"; [ $n -ge 4 ] && why="no CPU progress 60s"
    if [ -n "$why" ]; then
      tsv=$(echo $cmd | awk '{print $2}'); outf=$(echo $tsv | sed 's#\.tsv$#.out#')
      lastt=$(grep -a "^AT\|^DT" $outf 2>/dev/null | tail -n 1 | cut -c1-90)
      echo "$(date '+%H:%M:%S') KILLED pid $pid ($why) tsv $tsv last-trial: $lastt" >> $L
      kill $pid
    fi
  done < $D/watchdog.ps
  sleep 15
done
