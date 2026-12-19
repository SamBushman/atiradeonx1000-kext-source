#!/bin/sh
# fork H (Dec 18, coordinator order 3): fault site (pc/lr/regs/bt) on BOTH sides for fault-only rows of any type (rz/ctx/imp), one process under gdb (FNFUZZ_ONE=S:0 / R:0). usage: faultsite2.sh LIST   (LIST lines: dir<TAB>row<TAB>addr ; dir = out8|out13|out_pc under d_solver). The row's env/spec/data/type come from its .id cmd line.
cd $HOME/rung3/fnf_F || exit 1
O=d_solver/gdb_fault2; mkdir -p $O
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_d230ada0/sbs/libGLProgrammability.dylib
while IFS="	" read dir row addr; do
  ID=d_solver/$dir/$row.$addr.id; [ -f "$ID" ] || { echo "NOID $dir $row $addr" >> $O/progress.txt; continue; }
  CMD=$(grep '^cmd ' $ID | sed 's/^cmd //')
  PRE=$(echo "$CMD" | sed 's/ sh .*//')
  REST=$(echo "$CMD" | sed 's/.* sh [^ ]*solver_run[a-z0-9_]*\.sh //')
  N=$(echo $REST | awk '{print $1}'); T=$(echo $REST | awk '{print $2}'); SP=$(echo $REST | awk '{print $3}'); DF=$(echo $REST | awk '{print $4}')
  SPD=""; for d in specs specs_fd specs_pc2 specs_regen3 specs_pc; do [ -f d_solver/$d/$SP ] && SPD=d_solver/$d && break; done
  [ -n "$SPD" ] || { echo "NOSPEC $row $addr $SP" >> $O/progress.txt; continue; }
  L=d_inproc/ip_glprogd230_$T/real.tsv; K=$O/$row.$addr
  (grep "^#" $L; awk -F"\t" -v n=$N '$2==n' $L) > $K.led.tsv
  for SD in S R; do
    cat > $K.$SD.cmd <<G
set confirm off
handle SIGALRM nostop noprint pass
run $K.led.tsv $ST $GB 1 $N
echo ===STOPPED===\n
info registers pc lr ctr r1 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 r28 r29 r30 r31
x/8i \$pc-16
bt 8
G
    (
      eval "export $PRE"
      export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=0 FNFUZZ_ARENA_KB=512
      [ $T = imp ] && export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv
      export FNFUZZ_GRAPHSPEC=$PWD/$SPD/$SP FNFUZZ_ONE=$SD:0
      [ "$DF" != "-" ] && [ -n "$DF" ] && export FNFUZZ_DATA=$PWD/$SPD/$DF
      BINX=$FNFUZZ_BIN; [ -x "$BINX" ] || BINX=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov4
      gdb -batch -x $K.$SD.cmd $BINX > $K.$SD.txt 2>&1
    )
  done
  echo "done $dir $row $addr" >> $O/progress.txt
done < "$1"
: > $O/ALL.done
