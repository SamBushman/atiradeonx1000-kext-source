#!/bin/sh
# fork H: single-process hang catch (FNFUZZ_ONE=S:0) with MY OWN wrapper timeout: after 25 s send SIGINT to the debuggee (a child of the gdb I started) and let gdb print pc/lr/bt. usage: gdb_hang.sh ROW TYPE SPEC SIDE(S|R)
cd $HOME/rung3/fnf_F || exit 1
N=$1; T=$2; SP=$3; SD=${4:-S}; mkdir -p d_solver/gdb
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_d230ada0/sbs/libGLProgrammability.dylib
L=d_inproc/ip_glprogd230_$T/real.tsv; (grep "^#" $L; awk -F"\t" -v n=$N '$2==n' $L) > d_solver/gdb/$N.led.tsv
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=0 FNFUZZ_ARENA_KB=512
export FNFUZZ_GRAPHSPEC=${SPECDIR:-$HOME/rung3/fnf_F/d_solver/specs_regen3}/$SP FNFUZZ_ONE=$SD:0
[ -n "$STUB" ] && export FNFUZZ_STUBFN=$STUB
cat > d_solver/gdb/hang.$N.cmd <<G
set confirm off
handle SIGALRM nostop noprint pass
run d_solver/gdb/$N.led.tsv $ST $GB 1 $N
echo ===INTERRUPTED===\n
info registers pc lr ctr r1 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
x/12i \$pc-24
bt 8
G
gdb -batch -x d_solver/gdb/hang.$N.cmd $HOME/rung3/g181_g1/fnfuzz_stubfn_cov4 > d_solver/gdb/$N.hang.txt 2>&1 &
GP=$!; i=0
while [ $i -lt 5 ]; do sleep 5; i=$((i+1)); done
DB=$(ps -axww -o pid,ppid | awk -v g=$GP '$2==g{print $1}' | head -n 1)
[ -n "$DB" ] && kill -INT $DB
j=0; while [ $j -lt 6 ] && kill -0 $GP 2>/dev/null; do sleep 5; j=$((j+1)); done
kill -0 $GP 2>/dev/null && kill $GP
echo "gdb_hang done $N debuggee=$DB"
