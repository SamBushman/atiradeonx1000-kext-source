#!/bin/sh
# gleng_watch2.sh NAME TRIAL SIDE WATCHADDR [NWORDS] - graph profile, in-process trial under gdb-696: break at the function entry, hardware-watch an arena word, print the first writers (pc, lr, 6 instructions before pc)
ulimit -u 280; U=$HOME/rung3; Z=$U/gleng_fz; O=$U/wi_g324/f7ee837fgh; cd $O; export PATH=/usr/local/bin:$PATH
NAME=$1; T=$2; SIDE=$3; W=$4
G="FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$Z/gleng_graph_spec.txt FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_STACKFILL=0 FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_DATA=$Z/data_addrs_f7ee837fgh.tsv FNFUZZ_ALARM_US=30000000"
ADDR=`env $G FNFUZZ_ONE=$SIDE:$T $U/fnf_F/fnfuzz_F344b $O/imp3.tsv $Z/GLEngine_stockcopy $U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt 200 $NAME 2>&1 | grep " at 0x" | sed 's/.* at \(0x[0-9a-f]*\) .*/\1/' | head -1`
cat > watch2_${NAME}_$SIDE.cmd <<EOC
set confirm off
break *$ADDR
run
watch *(int*)$W
commands
printf "HIT pc=%x lr=%x\n", \$pc, \$lr
x/8i \$pc-24
continue
end
continue
continue
continue
quit
EOC
env $G FNFUZZ_ONE=$SIDE:$T gdb -batch -x watch2_${NAME}_$SIDE.cmd --args $U/fnf_F/fnfuzz_F344b $O/imp3.tsv $Z/GLEngine_stockcopy $U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt 200 $NAME 2>&1 | grep -E "^HIT|^0x[0-9a-f]+ <|^0x[0-9a-f]+:|Old value|New value|exited|entry" | cut -c1-120 > watch2_${NAME}_$SIDE.txt
echo "entry=$ADDR"; head -40 watch2_${NAME}_$SIDE.txt
