#!/bin/sh
# glwindow_head353_smoke.sh (fork G, Dec 18, #353): GL smoke on the head353 set (nn GLDriver 2f9b2c2f + head352 rest). Run ON the G5; not a timing run.
# Order: precheck, record installed gl2 md5s (loaded_check), swap head353 (md5 verified), loaded_check must say SET=head353, F's glReadPixels repros (GL_VERSION/GL_RENDERER line inside), then swap back to gl2 and verify.
ulimit -u 280; R=$HOME/rung3/perf_p2/repro; H=$HOME/rung3/swap_head; O=$HOME/rung3/gld59/out_head353_smoke; mkdir -p $O; cd $R || exit 1
sh $H/g5_precheck.sh $O/precheck_before.txt > /dev/null 2>&1; tail -1 $O/precheck_before.txt
sh $H/loaded_check.sh > $O/loaded_before.txt 2>&1; grep "^SET=" $O/loaded_before.txt
grep -q "^SET=gl2\$" $O/loaded_before.txt || { echo "ABORT: installed set is not gl2 before the swap"; exit 2; }
sudo sh $H/swap_us3.sh head353 2>&1 | tail -1 | tee $O/swap_in.txt
sh $H/loaded_check.sh > $O/loaded_head353.txt 2>&1; grep "^SET=" $O/loaded_head353.txt
if grep -q "^SET=head353\$" $O/loaded_head353.txt; then
  for b in repro_g7O0 repro_g7O1 repro_g40O0; do echo == $b; ./$b; echo rc=$?; done > $O/OUT_head353.txt 2>&1
  echo "head353: `grep -c FRAME_CLOBBER $O/OUT_head353.txt` FRAME_CLOBBER lines; rcs: `grep rc= $O/OUT_head353.txt | tr '\n' ' '`; `grep -h GL_VERSION $O/OUT_head353.txt | sort -u | tr '\n' ' '`"
else echo "installed set is not head353: no run"; fi
sudo sh $H/swap_us3.sh gl2 2>&1 | tail -1 | tee $O/swap_back.txt
sh $H/loaded_check.sh > $O/loaded_after.txt 2>&1; grep "^SET=" $O/loaded_after.txt; cat $O/loaded_after.txt | tail -7
