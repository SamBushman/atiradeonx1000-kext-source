#!/bin/sh
# fork H: single-trial live catch. gdbcatch.sh ROWNAME SPEC SIDE(S|R) TRIAL TYPE  -> d_solver/gdb/<row>.<side><trial>.txt
cd $HOME/rung3/fnf_F || exit 1
LED=${LED:-d_solver/out/$1.real.tsv}; N=$1; SP=$2; SD=$3; TRL=$4; T=$5; mkdir -p d_solver/gdb
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_d230ada0/sbs/libGLProgrammability.dylib
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=0
export FNFUZZ_GRAPHSPEC=$HOME/rung3/fnf_F/d_solver/specs/$SP FNFUZZ_ARENA_KB=512 FNFUZZ_ONE=$SD:$TRL
cat > d_solver/gdb/cmd.$N.$SD$TRL <<G
set confirm off
set height 0
handle SIGALRM nostop noprint pass
run $LED $ST $GB 1 $N
echo ===SIG===\n
info registers
echo ===PCINSNS===\n
x/12i \$pc-24
echo ===BT===\n
bt 6
info sharedlibrary
x/8i 0x97bebd58
echo ===LR===\n
x/6i \$lr-16
G
gdb -batch -x d_solver/gdb/cmd.$N.$SD$TRL $HOME/rung3/g181_g1/fnfuzz_stubfn > d_solver/gdb/$N.$SD$TRL.txt 2>&1 &
GP=$!; i=0; while [ $i -lt 24 ] && kill -0 $GP 2>/dev/null; do sleep 5; i=$((i+1)); done; kill $GP 2>/dev/null
echo done $N $SD$TRL
