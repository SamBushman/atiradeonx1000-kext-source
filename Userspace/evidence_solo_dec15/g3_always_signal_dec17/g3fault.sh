# g3fault.sh TAG(rz|ctx|imp) NAME TRIAL : gdb one trial, S and R, fault pc/insn/regs
ulimit -u 280
cd $HOME/rung3/fnf_F || exit 1
T=$1; N=$2; TR=$3
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000
export FNFUZZ_GRAPHSPEC=$PWD/d_g3/glp_g3_spec.txt
if [ $T = imp ]; then export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv; fi
printf 'run\nx/2i $pc\ninfo registers\nbt 4\n' > /tmp/g3f.cmd
for W in S R; do echo "=== $T $N $W:$TR"; FNFUZZ_ONE=$W:$TR gdb -batch -x /tmp/g3f.cmd --args ./fnfuzz_F343 d_inproc/ip_glprogb7_$T/real.tsv $ST $GB 20 $N 2>&1 | grep -a "signal\|=>\|^0x\|^r[0-9]* \|^#[0-9]\|^pc\|^lr\|^dar" | grep -av "^r1 \|^r0 " | head -34 | cut -c1-110 | tr '\n' ';' | sed 's/;r/ r/g'; echo; done
