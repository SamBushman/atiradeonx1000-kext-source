#!/bin/sh
# perf_gl_userspace_compare.sh OUTDIR [VISITS=10] [WARMUPS=3]   (dev machine) - THREE-SET userspace comparison (PERF_PLAN P1).
# Sets (all with the STOCK kext; only the six userspace files change, via ~/rung3/swap_head/swap_us3.sh on the G5, md5-verified before and after):
#   stock = Apple originals, gl2 = the Dec 8 OpenGL 2.1 backport set, head = the final image set (swap_head/head), stock_aa = stock again under another label (A/A noise control).
# Order: interleaved, one pass over the sets per visit, order reversed on even visits (stock gl2 head stock_aa | stock_aa head gl2 stock) so drift cancels.
# Each visit = swap + loaded_check.sh (installed set must equal the expected one, else abort) + killall Dock + settle + the five Tests/userspace/perf_gl_* programs.
# The first WARMUPS visits per set are run and DISCARDED (kept in OUTDIR/warmup/). Output: OUTDIR/<set>/run<k>_methods.txt ; evaluate with Tools/perf_three_way.py OUTDIR.
# env: SETS="stock gl2 head stock_aa" (a name ending _aa runs the mode before the underscore), SRC=srchead (G5 source tree under ~/rung3 with the built perf_gl_* programs), SETTLE=20 (s after swap).
# Never a gld_redirect log in a timed run (#232). Always leave the G5 on gl2 at the end (the default installed set): the script restores it and verifies.
O=${1:?outdir}; V=${2:-10}; W=${3:-3}; SETS=${SETS:-"stock gl2 head stock_aa"}; SRC=${SRC:-src_g324}; SETTLE=${SETTLE:-20}
PROGS="features pipeline scale statechange upload"
mkdir -p "$O/warmup"; for s in $SETS; do mkdir -p "$O/$s"; done
mode_of() { case $1 in *_aa) echo ${1%_aa};; *) echo $1;; esac; }
visit() { # set outfile_prefix_dir runfile
  s=$1; d=$2; f=$3; m=`mode_of $s`
  timeout 120 ssh G5 "sudo sh \$HOME/rung3/swap_head/swap_us3.sh $m 2>&1 | tail -1; sh \$HOME/rung3/swap_head/loaded_check.sh | grep '^SET='; killall Dock; true" > "$O/.sw" 2>&1
  cat "$O/.sw" >> "$O/driver.log"
  grep -q "all 6 md5 verified" "$O/.sw" && grep -q "^SET=$m\$" "$O/.sw" || { echo "ABORT: swap/check failed for $s ($m)" >> "$O/driver.log"; return 1; }
  sleep $SETTLE
  for p in $PROGS; do
    timeout 900 ssh G5 "cd \$HOME/rung3/$SRC/Tests/userspace && sh ../with_gl_holder.sh ./perf_gl_$p" >> "$d/$f" 2>> "$O/driver.log" || echo "perf_gl_$p $s rc=$?" >> "$O/driver.log"
  done
}
restore() { timeout 120 ssh G5 "sudo sh \$HOME/rung3/swap_head/swap_us3.sh gl2 2>&1 | tail -1; sh \$HOME/rung3/swap_head/loaded_check.sh | grep '^SET='" >> "$O/driver.log" 2>&1; }
trap restore EXIT
echo "start `date +%T` visits=$V warmups=$W sets=$SETS" >> "$O/driver.log"
w=1; while [ $w -le $W ]; do for s in $SETS; do visit $s "$O/warmup" "${s}_w${w}.txt" || exit 1; done; w=$((w+1)); done
v=1; while [ $v -le $V ]; do
  if [ $((v % 2)) = 1 ]; then ORDER="$SETS"; else ORDER=""; for s in $SETS; do ORDER="$s $ORDER"; done; fi
  for s in $ORDER; do visit $s "$O/$s" "run${v}_methods.txt" || exit 1; done
  echo "visit $v done `date +%T`" >> "$O/driver.log"; v=$((v+1))
done
echo "done: $O (G5 restored to gl2 by trap)" >> "$O/driver.log"
