# jb_solo_scan (fork H Dec 28): STACKFILL exposure scan, GLDriver solo harness (fnfuzz_Fsolo3, one image per process), recipe of the credit runs (solofull.sh env, FNFUZZ_STACKFILL=0 and STACKFILL2 unset), same-length argv/env/image paths. Legs per shard: S (stock) and R (head bb5744bd) at fills 00000000 / 5a5a5a5a / ffffffff (equal-length env strings), per-trial st/r3/dg compared across fills by scan_eval2.py (stock_*/head_* file names; X legs absent: solo mode has no stock-twice check).
# CTL=1: injected controls: patched stock copy (p..) run as SOLO=R on copy ledger = stock side; patched head copy (q..) = head side.
export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
ulimit -u 280
U=$HOME/rung3; F=$U/fnf_F; O=$U/gld6/solscan_@TAG@; mkdir -p $O; L=$U/gld6/@INDIR@
ST=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; D=$F/d_solo/img_gld; CPY=$D/cccccccccccccccccccccc; RB=$D/rrrrrrrrrrrrrrrrrrrrrr
[ "$CTL" = 1 ] || { [ "$(md5 -q $RB)" = bb5744bd26f772082a7071faca75f7e5 ] && [ "$(md5 -q $ST)" = 5d63b5e3d86e770daa6aee657bc784c2 ] || { echo wrong-image > $O/INVALID; exit 1; }; }
BIN=$F/fnfuzz_Fsolo3
cd $F || exit 1
echo "$(date "+%b %d %H:%M:%S") pid=$$ @TAG@ GLDriver solo STACKFILL scan (stock S + head R, fills 0/5a/ff, N=@N@, fnfuzz_Fsolo3 $(md5 -q $BIN)) adds: @ADDS@ (fork H)" >> $U/inflight.txt
for LEDF in $L/so_*_s??.tsv; do
  S=$(basename $LEDF .tsv); P=$O/s${S#so_}; mkdir -p $P; cp $LEDF $P/ledger.tsv; touch $P/noX
  echo "type=solo trials=@N@ ledger=$LEDF" > $P/info.txt
  leg() { SIDE=$1; NM=$2; FILL=$3
    case $SIDE in
      stock) W=S; LL=$P/ledger.tsv; A=$RB; OTH=$ST,$RB;;
      head) W=R; LL=$P/ledger.tsv; A=$RB; OTH=$ST,$RB;;
      cstock) W=R; LL=$P/ledger_c.tsv; A=$D/pppppppppppppppppppppp; OTH=$ST,$RB;;
      chead) W=R; LL=$P/ledger.tsv; A=$D/qqqqqqqqqqqqqqqqqqqqqq; OTH=$ST,$RB;;
    esac
    (export FNFUZZ_STACKFILL=$FILL FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000 FNFUZZ_SOLO_OTHER=$OTH FNFUZZ_SOLO=$W
     ./fnfuzz_Fsolo3 $LL $ST $A @N@ > $P/${SIDE}_$NM.out 2> $P/${SIDE}_$NM.err; echo $? > $P/${SIDE}_$NM.rc) }
  if [ "$CTL" = 1 ]; then
    awk -F'\t' 'BEGIN{OFS="\t"}{$4=$3;print}' $LEDF > $P/ledger_c.tsv
    for SIDE in cstock chead; do leg $SIDE F0 00000000; leg $SIDE F5 5a5a5a5a; leg $SIDE Ff ffffffff; done
    for k in F0 F5 Ff; do for f in out err rc; do cp $P/cstock_$k.$f $P/stock_$k.$f; cp $P/chead_$k.$f $P/head_$k.$f; done; done
  else
    for SIDE in stock head; do leg $SIDE F0 00000000; leg $SIDE F5 5a5a5a5a; leg $SIDE Ff ffffffff; done
  fi
done
touch $O/DONE
echo "$(date "+%b %d %H:%M:%S") @TAG@ done" >> $U/inflight.txt
