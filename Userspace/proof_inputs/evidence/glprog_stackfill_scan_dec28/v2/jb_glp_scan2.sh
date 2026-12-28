# jb_glp_scan2 (fork H Dec 28, v2 after coordinator/G blind-spot list): libGLProgrammability in-process STACKFILL exposure scan.
# Legs per shard: stock side (stock vs byte copy of stock) and head side (b7 head image vs byte copy of it, rebuilt-vs-rebuilt), each: same-fill 0 / 5a5a5a5a / ffffffff (stock-side per-trial status/r3/dg compared across fills) and cross-fill (STACKFILL != STACKFILL2: the harness runs the function twice with different fills; a difference is an ND line / ndtrials, covers typed i and d (f1) rows).
export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
ulimit -u 280
U=$HOME/rung3; F=$U/fnf_F; O=$U/gld6/glpscan_@TAG@; mkdir -p $O; L=$U/gld6/@INDIR@
BIN=$U/proof_h/cov/fnfuzz_cov; ST=${CTL_ST:-/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib}; SC=${CTL_SC:-$F/d_ctl/stock_copy.dylib}
HD=${CTL_HD:-$U/us_b7f2a7aa/sbs/libGLProgrammability.dylib}; HC=${CTL_HC:-$U/gld6/glpscan_ctl/head_b7_copy.dylib}
[ -n "$CTL_ST" ] || [ "$(md5 -q $SC)" = "$(md5 -q $ST)" ] || { echo "stock copy differs from stock" > $O/INVALID; exit 1; }
[ -n "$CTL_ST" ] || [ "$(md5 -q $HC)" = "$(md5 -q $HD)" ] || { echo "head copy differs from head" > $O/INVALID; exit 1; }
[ -n "$CTL_ST" ] || [ "$(md5 -q $HD)" = b3f46dfbbbe17245aae7cc804f003549 ] || { echo wrong-head > $O/INVALID; exit 1; }
[ "$(md5 -q $BIN)" = 2c4b2106c50718079fe2c91e2dec3631 ] || { echo wrong-bin > $O/INVALID; exit 1; }
cd $F || exit 1
echo "$(date "+%b %d %H:%M:%S") pid=$$ @TAG@ glprog in-process STACKFILL scan v2 (stock+head sides, fills 0/5a5a5a5a/ffffffff + cross-fill ND, N=@N@, fnfuzz_cov 2c4b2106) adds: @ADDS@ (fork H)" >> $U/inflight.txt
for T in @TYPES@; do
  for LED in $L/v2_${T}_s??.tsv; do
    S=$(basename $LED .tsv); P=$O/s${T}_${S#v2_${T}_s}; mkdir -p $P; cp $LED $P/ledger.tsv; cp ${LED%.tsv}_h.tsv $P/ledger_h.tsv
    echo "type=$T trials=@N@ ledger=$LED" > $P/info.txt
    leg() { SIDE=$1; NM=$2; SF=$3; SF2=$4
      if [ $SIDE = stock ]; then A=$ST; B=$SC; LL=$P/ledger.tsv; else A=$HD; B=$HC; LL=$P/ledger_h.tsv; fi
      (export FNFUZZ_STACKFILL=$SF FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
       [ -n "$SF2" ] && export FNFUZZ_STACKFILL2=$SF2
       if [ $T = imp ]; then export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$F/nargs_glprog.tsv; fi
       $BIN $LL $A $B @N@ > $P/${SIDE}_$NM.out 2> $P/${SIDE}_$NM.err; echo $? > $P/${SIDE}_$NM.rc) }
    for SIDE in stock head; do
      leg $SIDE F0 0 ""; leg $SIDE F5 5a5a5a5a ""; leg $SIDE Ff ffffffff ""
      leg $SIDE X05 0 5a5a5a5a; leg $SIDE X5f 5a5a5a5a ffffffff
    done
  done
done
touch $O/DONE
echo "$(date "+%b %d %H:%M:%S") @TAG@ done" >> $U/inflight.txt
