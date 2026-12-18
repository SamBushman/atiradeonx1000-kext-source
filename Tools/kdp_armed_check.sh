#!/bin/sh
# kdp_armed_check.sh   (run on the DEV machine)  PERF_PLAN: "kdpd armed for long phases". Prints ARMED or NOT ARMED (+ why); exit 0 / 1.
# Procedure behind it (from ~/g5logs/kdp2, memory g5-halt-dec12 / dec14; rehearsal #1 failed because the kernel's kdp IP/MAC were ZERO):
#  1. static ARP entry for the G5 on the laptop:  ip neigh show 192.168.5.85  must show lladdr 00:16:cb:39:ae:49 PERMANENT   (re-add after laptop/NetworkManager restart:
#       sudo ip neigh replace 192.168.5.85 lladdr 00:16:cb:39:ae:49 dev wlp0s20f3 nud permanent)
#  2. daemon: `python3 kdpd.py 192.168.5.85 --port 41151 --root real --plan real/plan.txt` running from ~/g5logs/kdp2 (start: cd ~/g5logs/kdp2 && nohup python3 kdpd.py 192.168.5.85 --port 41151 --root real --plan real/plan.txt > real/kdpd.stdout 2>&1 < /dev/null &),
#     log real/kdpd.log shows "waiting for the debugger" within the last 60 s.
#  3. G5 watcher (root, ~/rung3/kdpwatch/watch.sh, one line / 10 s into watch.log): last line < 60 s old and ipmac=c0a805550016cb39ae49 (kernel kdp ip 192.168.5.85 + en1 MAC) i.e. NOT zeros.
#     (status.sh prints WATCH_DEAD even when alive: watch.pid is stale because the watcher runs as root; trust the log age.)  After ANY G5 reboot re-run this: the identity is set after boot.
#  4. optional notifier: nohup sh ~/g5logs/kdp2/alert.sh > ~/g5logs/kdp2/alert.out &   (exits = alert when the identity changes, the watcher dies or ssh fails 3x)
#  Do NOT run the DebugTest.kext rehearsal during a measured/stability block: it halts the machine by design. On a halt: ls -dt ~/g5logs/kdp2/real/cap_*; do not press c / reboot until captured/photographed.
ok=1; why=""
a=`ip neigh show 192.168.5.85`; echo "$a" | grep -q "00:16:cb:39:ae:49" && echo "$a" | grep -q PERMANENT || { ok=0; why="$why arp-entry-missing;"; }
ps -eo args | grep -a "kdpd.py 192.168.5.85" | grep -v grep >/dev/null || { ok=0; why="$why kdpd-not-running;"; }
now=`date +%s`; lm=`stat -c %Y $HOME/g5logs/kdp2/real/kdpd.log 2>/dev/null || echo 0`; [ $((now-lm)) -lt 60 ] || { ok=0; why="$why kdpd.log-stale($((now-lm))s);"; }
l=`timeout 20 ssh -o ConnectTimeout=8 -o BatchMode=yes G5 'tail -1 $HOME/rung3/kdpwatch/watch.log; date +%H:%M:%S' 2>/dev/null`
[ -n "$l" ] || { ok=0; why="$why g5-unreachable;"; }
t=`echo "$l" | sed -n 2p`; w=`echo "$l" | sed -n 1p`
echo "$w" | grep -q "ipmac=c0a805550016cb39ae49" || { ok=0; why="$why kdp-identity-wrong-or-zero;"; }
ws=`echo "$w" | cut -c1-8`; if [ -n "$t" ] && [ -n "$ws" ]; then d=$(( $(date -d "$t" +%s) - $(date -d "$ws" +%s) )); [ $d -ge 0 ] && [ $d -lt 60 ] || { ok=0; why="$why watcher-line-stale(${d}s);"; }; fi
echo "arp: $a"; echo "watch: `echo $w | cut -c1-80`"
[ $ok = 1 ] && { echo ARMED; exit 0; } || { echo "NOT ARMED:$why"; exit 1; }
