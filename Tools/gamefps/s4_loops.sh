#!/bin/sh
# s4_loops.sh OUTDIR SIDE [WHICH="ut2004 doom3 halo"]   (dev machine)  PERF_PLAN S4: games as STABILITY runs on the installed head set (fresh boot per game block, precheck first).
#   ut2004 : bot match, 30 min (SECS=1800), 4 maps (DM-Antalus ONS-Torlan DM-Rankin DM-Gael), high preset, 1 visit each (spectating, 8 bots; one 30 s warm-up is discarded by ut2004_run_side.sh)
#   doom3  : timedemo demo1 looped 20x at 1920x1080 high (rounds=20; frame counts must be identical every round)
#   halo   : timedemo looped 20x, 800x600 high (halo_run_side.sh repeats=20; every Timedemo.txt must show the same Frames)
# Each block: loaded_check (SET must be head), panic.log size before/after, G5 reachable between blocks; stops at the first failure (a missing run summary / ssh dead).
# Pass criteria (PERF_PLAN): no crash/hang/panic, identical frame counts, screenshots equal gl2 at fixed frames (compare with the gl2 run of the same loop separately).
O=${1:?outdir}; SIDE=${2:?side}; W=${3:-"ut2004 doom3 halo"}; T=$(dirname "$0"); mkdir -p "$O"; L=$O/s4.log
chk() { timeout 60 ssh G5 "sh \$HOME/rung3/swap_head/loaded_check.sh | grep '^SET='; ls -l /Library/Logs/panic.log | awk '{print \$5}'; uptime" >> $L 2>&1; }
for g in $W; do
  echo "$(date +%T) block $g start" >> $L; chk
  case $g in
    ut2004) sh $T/ut2004_run_side.sh $O/ut2004 $SIDE 1 1800 "DM-Antalus ONS-Torlan DM-Rankin DM-Gael" "high" >> $L 2>&1;;
    doom3)  sh $T/doom3_run_side.sh $O/doom3 $SIDE 20 "1920x1080" "high" "demo1" >> $L 2>&1;;
    halo)   mkdir -p $O/halo; timeout 7200 ssh G5 "cd \$HOME/rung3/gamefps && GI=\$HOME/rung3/gui_input sh halo_run_side.sh ${SIDE}_loop 800x600 high 20" >> $L 2>&1;;
  esac
  echo "$(date +%T) block $g end rc=$?" >> $L; chk
  timeout 30 ssh G5 true || { echo "G5 UNREACHABLE after $g: stop (see kdp captures)" >> $L; exit 1; }
done
echo "$(date +%T) s4 done" >> $L
