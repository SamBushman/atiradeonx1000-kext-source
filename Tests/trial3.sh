#!/bin/sh
# trial3.sh TAG "FEATURES" "WINDOWS": reboot G5, wait, settle, perf_bisect FEATURES (if any) then WINDOWS (attached ssh); print summary
TAG=$1; F=$2; WN=$3
ssh G5 'sudo reboot' </dev/null >/dev/null 2>&1
sleep 120
i=0; while [ $i -lt 100 ]; do if ssh -o ConnectTimeout=5 G5 'ps auxww | grep -c "[D]ock"; ps auxww | grep -c "[F]inder"' </dev/null 2>/dev/null | tr '\n' ' ' | grep -q '^1 1'; then break; fi; sleep 15; i=$((i+1)); done
sleep 150
ssh G5 "cd ~/rung3/final_eval && sh perf_bisect.sh ${TAG}_feat $F && sh perf_bisect.sh ${TAG}_win $WN" </dev/null >/dev/null 2>&1
ssh G5 "grep '^${TAG}_' ~/rung3/perf_bisect/summary.log" </dev/null | cut -c1-110 | sed 's/variants:.*//' | grep -v "^$"
