#!/bin/sh
# solo_bisect.sh (G, Dec 28): bisect the 8192-word stack-fill area for the uninitialised slot behind a head-only RUNINIT/ND flag, using the proven FNFUZZ_STACKFILL_SOLO (cov18).  RUN BY H ON THE G5 (G runs nothing native).
# usage: sh solo_bisect.sh LEDGER.tsv OUTDIR [REPS] [SIDE]   SIDE = head (default; head image vs its copy) or stock (stock libGLProgrammability vs stock_copy; use with ledger_solo_ParseOperandC4_stock.tsv)
# (old usage text follows) sh solo_bisect.sh LEDGER_H.tsv OUTDIR [REPS]     LEDGER_H = ledger_solo_leak_hard_head.tsv (anchor _AddAtom dc90 dc90 + row 469 std__string___M_leak_hard, head-only: head image vs its byte-identical copy)
# Procedure: whole range first (flag must appear in >= 2 of REPS runs, else INCONSISTENT = timing/alarm noise, stop). Then repeatedly: test [lo,mid]; if flagged -> hi=mid; else test [mid+1,hi]; if flagged -> lo=mid+1; else BOTH-HALVES-NEEDED (slot needs words from both halves: stop and report lo,hi). End: lo==hi = word index k (0 = nearest the harness frame).
# A range is FLAGGED when >= 2 of REPS runs (default 3) print at least one RUNINIT line for the row.  Every run output is kept in OUTDIR; RESULT.txt has the verdict.
export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
LH=$1; O=$2; REPS=${3:-3}; SIDE=${4:-head}; U=$HOME/rung3; mkdir -p $O
B18=$U/g181_g1/fnfuzz_stubfn_cov18
HD=$U/us_b7f2a7aa/sbs/libGLProgrammability.dylib; HC=$U/gld6/glpscan_ctl/head_b7_copy.dylib
[ "$(md5 -q $B18)" = d159df0b96d077d6fbf9eed03e006532 ] || { echo wrong-cov18 > $O/INVALID; exit 1; }
[ "$(md5 -q $HD)" = b3f46dfbbbe17245aae7cc804f003549 ] || { echo wrong-head > $O/INVALID; exit 1; }
[ "$(md5 -q $HC)" = "$(md5 -q $HD)" ] || { echo head-copy-differs > $O/INVALID; exit 1; }
if [ "$SIDE" = stock ]; then HD=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; HC=$U/fnf_F/d_ctl/stock_copy.dylib; [ "$(md5 -q $HC)" = "$(md5 -q $HD)" ] || { echo stock-copy-differs > $O/INVALID; exit 1; }; fi
BASE="FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000"
N=0
flagged() { # LO HI -> prints count of reps with RUNINIT, returns 0 if >=2
  c=0; r=1
  while [ $r -le $REPS ]; do
    N=$((N+1)); T=$O/run${N}_$1_$2_rep$r
    env $BASE FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_STACKFILL_SOLO=$1-$2:5a5a5a5a $B18 $LH $HD $HC 60 > $T.out 2> $T.err; echo $? > $T.rc
    if grep -a "RUNINIT" $T.out > /dev/null 2>&1; then c=$((c+1)); fi
    r=$((r+1))
  done
  echo "$(date "+%b %d %H:%M:%S") range $1-$2 flagged_reps=$c/$REPS" >> $O/LOG.txt
  [ $c -ge 2 ]
}
lo=0; hi=8191
if ! flagged $lo $hi; then echo "INCONSISTENT: whole range not flagged in >=2/$REPS reps (alarm/timing noise or no fill-dependent slot)" > $O/RESULT.txt; touch $O/DONE; exit 0; fi
while [ $lo -lt $hi ]; do
  mid=$(( (lo+hi)/2 ))
  if flagged $lo $mid; then hi=$mid
  elif flagged $((mid+1)) $hi; then lo=$((mid+1))
  else echo "BOTH-HALVES-NEEDED at range $lo-$hi (mid $mid): slot depends on words from both halves or flag is intermittent" > $O/RESULT.txt; touch $O/DONE; exit 0; fi
done
echo "SLOT word index k=$lo (0 = nearest the harness frame; SOLO_INFO top_below_sp gives the byte offset: k occupies [entry_sp - top_below_sp - 4k, +4))" > $O/RESULT.txt
env $BASE FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_STACKFILL_SOLO=$lo-$lo:5a5a5a5a FNFUZZ_STACKFILL_SOLO_INFO=1 $B18 $LH $HD $HC 60 > $O/final.out 2> $O/final.err; echo $? > $O/final.rc
touch $O/DONE
