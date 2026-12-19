#!/bin/sh
# fork H: fault site (pc/lr/bt) for the 4 _examine_objects fault-vs-fault rows on BOTH sides (FNFUZZ_ONE=S:0 / R:0, in-process, under gdb). Per-row env (STUBFN, FAULT, BIN) comes from the row's cmds_fd.tsv command, type imp setup as in solver_run_d230s.sh.
cd $HOME/rung3/fnf_F || exit 1
O=d_solver/gdb_fault; mkdir -p $O
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_d230ada0/sbs/libGLProgrammability.dylib
N=_examine_objects; L=d_inproc/ip_glprogd230_imp/real.tsv
grep "^$N	" cmds_fd.tsv | while IFS="	" read row addr typ nm cmd cls; do
  SP=$(echo "$cmd" | sed 's/.* imp \([^ ]*\) .*/\1/')
  PRE=$(echo "$cmd" | sed 's/ sh .*//')
  for SD in S R; do
    (grep "^#" $L; awk -F"\t" -v n=$N '$2==n' $L) > $O/$N.led.tsv
    cat > $O/$N.$addr.$SD.cmd <<G
set confirm off
handle SIGALRM nostop noprint pass
run $O/$N.led.tsv $ST $GB 1 $N
echo ===STOPPED===\n
info registers pc lr ctr r1 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
x/8i \$pc-16
bt 8
G
    (
      eval "export $PRE"
      export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=0 FNFUZZ_ARENA_KB=512
      export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv
      export FNFUZZ_GRAPHSPEC=$HOME/rung3/fnf_F/d_solver/specs_fd/$SP FNFUZZ_ONE=$SD:0
      gdb -batch -x $O/$N.$addr.$SD.cmd $FNFUZZ_BIN > $O/$N.$addr.$SD.txt 2>&1
    )
  done
done
: > $O/ALL.done
