#!/bin/sh
# gleng_attach1.sh NAME TRIAL - ONERUN rebuilt trial with a 60 s watchdog; after 6 s attach gdb-696 to the hung child: pc/lr/regs, code around pc, stack
ulimit -u 280; U=$HOME/rung3; O=$U/wi_g324/f7ee837fgh; cd $O; NAME=$1; T=$2
FNFUZZ_ONE=R:$T FNFUZZ_ONERUN=1 FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_ALARM_US=60000000 $U/fnf_F/fnfuzz_F344b $O/st14_ctx.tsv $U/gleng_fz/GLEngine_stockcopy $U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt 24 $NAME > att_$NAME.out 2>&1 &
P=$!
sleep 8
ps -axww -o pid,ppid,stat,%cpu,command | grep "[f]nfuzz_F344b.*st14_ctx" > att_$NAME.ps
CH=`ps -axww -o pid,ppid,command | grep "[f]nfuzz_F344b.*st14_ctx" | awk -v p=$P '$2==p{print $1}' | head -1`
echo "parent=$P child=$CH" > att_$NAME.info
printf 'set confirm off\nprintf "PC=%%x LR=%%x CTR=%%x\\n", $pc, $lr, $ctr\ninfo registers\nx/32i $pc-64\nx/16wx $r1\nbt 8\ndetach\nquit\n' > att_$NAME.cmd
[ -n "$CH" ] && gdb -batch -x att_$NAME.cmd -p $CH > att_$NAME.gdb 2>&1
kill $CH 2>/dev/null; wait $P 2>/dev/null
