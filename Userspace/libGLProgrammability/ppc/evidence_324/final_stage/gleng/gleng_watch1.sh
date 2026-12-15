#!/bin/sh
# gleng_watch1.sh NAME TRIAL SIDE ENTRY WATCHADDR - in-process trial, break at the function entry, hardware-watch a word, print pc/lr and code at each hit
ulimit -u 280; U=$HOME/rung3; O=$U/wi_g324/f7ee837fgh; cd $O
cat > watch1_$1_$3.cmd <<EOC
set confirm off
break *$4
run
watch *(int*)$5
commands
printf "HIT pc=%x lr=%x r0=%x\n", \$pc, \$lr, \$r0
x/6i \$pc-16
continue
end
continue
quit
EOC
FNFUZZ_ONE=$3:$2 FNFUZZ_INTERPOSE=1 FNFUZZ_ALARM_US=30000000 gdb -batch -x watch1_$1_$3.cmd --args $U/fnf_F/fnfuzz_F344b $O/imp3_16.tsv $U/gleng_fz/GLEngine_stockcopy $U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt 200 $1 2>&1 | grep -E "^HIT|^0x|Hardware|Old value|New value|exited|Breakpoint|rebuilt .* at|stock .* at" | cut -c1-120
