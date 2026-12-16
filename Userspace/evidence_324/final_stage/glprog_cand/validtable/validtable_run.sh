#!/bin/sh
# run on the G5: ./validtable_run.sh  (stock, head, and a stock-copy control; one process each, sequential = 1 job)
cd ~/rung3/g181_vt || exit 1
S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; H=$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib
cp $S ./stockcopy.dylib
for w in stock:$S head:$H ctl:./stockcopy.dylib; do n=${w%%:*}; l=${w#*:}; ./vt $l > $n.out 2>$n.err; echo "$n rc=$? lines=$(wc -l < $n.out)"; done
cmp stock.out ctl.out && echo "control == stock"
diff stock.out head.out > diff.txt; echo "diff lines: $(wc -l < diff.txt)"
