#!/bin/sh
# glwindow_a_repro.sh   (run ON the G5 when the coordinator opens the GL window; exclusive GL, no fuzz/soak running; ssh or console)
# Item a) of the GL window: F's glReadPixels frame-clobber repro (~/rung3/perf_p2/repro/repro_g7O0 / _g7O1 / _g40O0) once per set stock, gl2, head352, then back to gl2.
# Per set: swap_us3.sh SET (md5 verified), loaded_check.sh must print SET=<set>, then the three binaries -> OUT_<set>.txt (rc lines inside). Output also in ~/rung3/perf_p2/repro/.
# If the CGL pbuffer context does not come up over ssh, run the same inner loop through `open -a Terminal x.command` (console session) and note it.
ulimit -u 280; R=$HOME/rung3/perf_p2/repro; H=$HOME/rung3/swap_head; cd $R || exit 1
sh $H/g5_precheck.sh $R/precheck_before.txt > /dev/null 2>&1; tail -1 $R/precheck_before.txt
for set in stock gl2 head352; do
  sudo sh $H/swap_us3.sh $set 2>&1 | tail -1
  sh $H/loaded_check.sh | grep "^SET=" | tee $R/loaded_$set.txt
  grep -q "^SET=$set\$" $R/loaded_$set.txt || { echo "ABORT: installed set is not $set"; break; }
  for b in repro_g7O0 repro_g7O1 repro_g40O0; do echo == $b; ./$b; echo rc=$?; done > $R/OUT_$set.txt 2>&1
  echo "$set: `grep -c FRAME_CLOBBER $R/OUT_$set.txt` FRAME_CLOBBER lines; rcs: `grep rc= $R/OUT_$set.txt | tr '\n' ' '`"
done
sudo sh $H/swap_us3.sh gl2 2>&1 | tail -1; sh $H/loaded_check.sh | grep "^SET="
