#!/bin/sh
# gdbone.sh KIND ID S|R TRIAL  -> gdb fault report for one image/trial (F's in-process env)
K=$1; ID=$2; S=$3; T=$4
ulimit -u 280; PATH=/usr/local/bin:$PATH; cd $HOME/rung3/fnf_F || exit 1
O=$HOME/rung3/gp_g; mkdir -p $O
cat > $O/g_${K}_${ID}_${S}${T}.gdb <<G
set confirm off
set height 0
run
continue
continue
info registers pc lr r1 r3
x/3i \$pc-4
bt 6
quit
G
export FNFUZZ_ONE=$S:$T

GDBCMD=$O/g_${K}_${ID}_${S}${T}.gdb sh $HOME/rung3/gp_one.sh $K $ID $((T+1)) > $O/g_${K}_${ID}_${S}${T}.out 2>&1
