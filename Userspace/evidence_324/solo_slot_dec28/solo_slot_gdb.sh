#!/bin/bash
# G Dec 28: single-trial gdb-696 recipe to name the stack slot / routine that reads the STACKFILL word
# in the two GLDriver solo-scan flags (H runs it on the G5 Tiger boot; G runs nothing native).
#   gld_drawPixelsAtRasterPos trial 18 mode 0 (stock st=10 at fill 0, st=11 at 5a5a5a5a: fault type depends on the fill)
#   vsDisassemble trial 92 mode 0 (st=14 = SIGALRM on every fill, digest depends on the fill)
# usage: solo_slot_gdb.sh TAG [SIDE]     TAG = suffix of the scan dir ~/rung3/gld6/solscan_TAG (the scanB tag); SIDE S (default, stock) or R (head)
# one trial per case/fill, fills 00000000 and 5a5a5a5a only; no scan. Output: ~/rung3/g181/solo_slot_TAG_SIDE/
export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
TAG=$1; SIDE=${2:-S}
U=$HOME/rung3; F=$U/fnf_F; D=$F/d_solo/img_gld
ST=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; RB=$D/rrrrrrrrrrrrrrrrrrrrrr
SC=$U/gld6/solscan_$TAG/srz_s00          # the shard ledger of the scan (row ids give the trial seeds)
O=$U/g181/solo_slot_${TAG}_$SIDE; mkdir -p $O
[ "$(md5 -q $RB)" = bb5744bd26f772082a7071faca75f7e5 ] && [ "$(md5 -q $ST)" = 5d63b5e3d86e770daa6aee657bc784c2 ] || { echo wrong-image > $O/INVALID; exit 1; }
[ -f $SC/ledger.tsv ] || { echo "no $SC/ledger.tsv" > $O/INVALID; exit 1; }
echo "$(date "+%b %d %H:%M:%S") pid=$$ solo_slot_gdb $TAG $SIDE (single-trial gdb, 2 cases x 2 fills; G recipe)" >> $U/inflight.txt
cd $F || exit 1
ENVC="FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_SOLO_OTHER=$ST,$RB FNFUZZ_SOLO=$SIDE"
for CS in gld_drawPixelsAtRasterPos:18 vsDisassemble:92; do
  N=${CS%%:*}; T=${CS##*:}
  ARGS=$(grep -a "^AT $N .*trial $T mode 0" $SC/stock_F0.out | head -1 | sed 's/.*args //')   # hex args of that trial, from H's raw out
  PTRS=""; for a in $ARGS; do case $a in 5???????) PTRS="$PTRS $a";; esac; done
  for FILL in 00000000 5a5a5a5a; do
    P=$O/${N}_$FILL
    # 0. same trial through the normal path (handlers) at this fill: must reproduce status/digest of the scan (validation)
    env $ENVC FNFUZZ_STACKFILL=$FILL FNFUZZ_ALARM_US=3000000 FNFUZZ_ONE=$SIDE:$T FNFUZZ_ONERUN=1 FNFUZZ_ONERUN_S=1 ./fnfuzz_Fsolo3 $SC/ledger.tsv $ST $RB 100 $N > $P.onerun.txt 2>&1
    # 1. function entry address (printed by FNFUZZ_ONE before the call; the call then runs in a plain process, may fault)
    env $ENVC FNFUZZ_STACKFILL=$FILL FNFUZZ_ALARM_US=3000000 FNFUZZ_ONE=$SIDE:$T ./fnfuzz_Fsolo3 $SC/ledger.tsv $ST $RB 100 $N > $P.entry.txt 2>&1
    ADDR=$(grep -a " at 0x" $P.entry.txt | head -1 | sed 's/.* at \(0x[0-9a-f]*\) trial.*/\1/')
    [ -n "$ADDR" ] || { echo "no entry address for $N $FILL" > $P.FAIL; continue; }
    DUMPP=""; for a in $PTRS; do DUMPP="$DUMPP
x/48wx 0x$a"; done
    # 2. phase P1: break at entry, dump, continue to the terminating signal (SEGV/BUS/ALRM), dump again
    cat > $P.p1.gdb <<EOF
set confirm off
set height 0
set width 0
set breakpoint pending on
unset environment LINES
unset environment COLUMNS
break *$ADDR
run
echo ==ENTRY==\n
info registers
x/256wx \$sp-0x400
$DUMPP
continue
echo ==STOP1==\n
info registers
x/16i \$pc-32
x/300wx \$sp-0x100
$DUMPP
EOF
    env $ENVC FNFUZZ_STACKFILL=$FILL FNFUZZ_ALARM_US=3000000 FNFUZZ_ONE=$SIDE:$T perl -e 'alarm 900; exec @ARGV' gdb -batch -x $P.p1.gdb --args ./fnfuzz_Fsolo3 $SC/ledger.tsv $ST $RB 100 $N > $P.p1.out 2>&1
    # 3. phase P2: instruction trace (pc only, 30000 steps, no alarm), for the first-divergence search between the two fills
    cat > $P.p2.gdb <<EOF
set confirm off
set height 0
set width 0
set breakpoint pending on
unset environment LINES
unset environment COLUMNS
break *$ADDR
run
set \$n = 0
while \$n < 30000
  stepi
  printf "T %x %x\n", \$pc, \$r1
  set \$n = \$n + 1
end
EOF
    env $ENVC FNFUZZ_STACKFILL=$FILL FNFUZZ_ONE=$SIDE:$T perl -e 'alarm 1500; exec @ARGV' gdb -batch -x $P.p2.gdb --args ./fnfuzz_Fsolo3 $SC/ledger.tsv $ST $RB 100 $N > $P.p2.out 2>&1
    echo "$N $FILL addr $ADDR p1 $(wc -l < $P.p1.out) p2 $(grep -c '^T ' $P.p2.out)" >> $O/summary.txt
  done
done
( cd $O && md5 -r * > MD5SUMS )
touch $O/DONE
echo "$(date "+%b %d %H:%M:%S") solo_slot_gdb $TAG $SIDE done" >> $U/inflight.txt
