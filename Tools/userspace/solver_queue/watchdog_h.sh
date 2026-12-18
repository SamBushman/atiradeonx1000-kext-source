#!/bin/sh
# fork H watchdog v2 (user ruling Dec 18: only kill processes the agent itself started). usage: watchdog_h.sh ROOTPID [ROOTPID...]  -- ROOTPIDs are the PIDs of MY runner scripts (e.g. run_all8.sh, chain14.sh).
# A process is a candidate ONLY if it is a DESCENDANT (ppid chain) of one of the given root PIDs AND is an fnfuzz binary; no name pattern is used to select across other agents' runs. Kill by PID at >=90 s CPU or 60 s without CPU progress; every kill is logged to d_solver/killed.log with the row/last trial. A killed row never counts as evidence.
D=$HOME/rung3/fnf_F/d_solver; L=$D/killed.log; S=$D/watchdog.state; : >> $S
ROOTS="$*"
while :; do
  ps -axww -o pid,ppid,time,command > $D/watchdog.ps
  # descendants of ROOTS (iterate to fixpoint)
  echo $ROOTS | tr ' ' '\n' > $D/watchdog.mine
  while :; do
    awk 'NR==FNR{m[$1]=1; next} ($2 in m) && !($1 in m){print $1}' $D/watchdog.mine $D/watchdog.ps > $D/watchdog.new
    [ -s $D/watchdog.new ] || break
    cat $D/watchdog.new >> $D/watchdog.mine
  done
  while read pid ppid cpu cmd; do
    grep -q "^$pid\$" $D/watchdog.mine || continue
    case "$cmd" in */fnfuzz_*) ;; *) continue;; esac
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
      echo "$(date '+%H:%M:%S') KILLED pid $pid ppid $ppid ($why) roots [$ROOTS] tsv $tsv last-trial: $lastt" >> $L
      kill $pid
    fi
  done < $D/watchdog.ps
  sleep 15
done
