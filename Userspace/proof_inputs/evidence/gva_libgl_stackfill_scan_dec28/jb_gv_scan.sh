# jb_gv_scan (fork H Dec 28): STACKFILL exposure scan for VA / GA / libGL credit ledgers (runs/head_small/{va,ga,libgl}_{rz,ctx,imp,hand}.tsv), same design as glprog v2: stock vs stock copy and head vs head copy, same-fill 00000000/5a5a5a5a/ffffffff + cross-fill ND (X05,X5f), fnfuzz_cov 2c4b2106, N=@N@, credit flags (RUNINIT NANCANON FLOATARGS LISTUNINF LAZYSTOCK2 LISTDIFFS=2; imp adds NANMODE + INTERPOSE + nargs_<c>.tsv). Head images = us_f7ee837fall (IMAGES.md, the credit images).
# CTL_ST/CTL_SC/CTL_HD/CTL_HC override images (injected control).
export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
ulimit -u 280
U=$HOME/rung3; F=$U/fnf_F; O=$U/gld6/gvscan_@TAG@; mkdir -p $O $O/img; L=$U/gld6/@INDIR@
BIN=$U/proof_h/cov/fnfuzz_cov; S=/Library/ATIRadeonX1000-Rebuilt/stock; H=$U/us_f7ee837fall
[ "$(md5 -q $BIN)" = 2c4b2106c50718079fe2c91e2dec3631 ] || { echo wrong-bin > $O/INVALID; exit 1; }
cd $F || exit 1
echo "$(date "+%b %d %H:%M:%S") pid=$$ @TAG@ VA/GA/libGL STACKFILL scan (stock+head sides, 3 fills + cross-fill ND, N=@N@, fnfuzz_cov 2c4b2106) adds: @ADDS@ (fork H)" >> $U/inflight.txt
for LED in $L/gv_*_s??.tsv; do
  case $LED in *_h.tsv) continue;; esac
  B=$(basename $LED .tsv); C=$(echo $B | cut -d_ -f2); T=$(echo $B | cut -d_ -f3)
  case $C in va) STK=$S/va_ATIRadeonX1000VADriver; HDI=$H/va/ATIRadeonX1000VADriver; HM=76ef8913c42097a402cbe7a4896743c3; SM=26e2e0281b7b9f77bf9d52911ec335b9;; ga) STK=$S/ga_ATIRadeonX1000GA; HDI=$H/ga/ATIRadeonX1000GA; HM=82bb02313825fcbdada4cb72bccb5d6c; SM=85ade3fd0bfa09e24e26bb12482dcf25;; libgl) STK=$S/libGL.dylib; HDI=$H/sbs/libGL.dylib; HM=d387cb69f60afb41bfc35773695d8a68; SM=ac62ab01d8fe244b25d3e35e9908f3c9;; esac
  if [ -n "$CTL_DIR" ]; then ST=$CTL_DIR/ctl_${C}_s.bin; SC=$CTL_DIR/ctl_${C}_s2.bin; HD=$CTL_DIR/ctl_${C}_h.bin; HC=$CTL_DIR/ctl_${C}_h2.bin
  else
    [ "$(md5 -q $STK)" = $SM ] && [ "$(md5 -q $HDI)" = $HM ] || { echo "wrong image $C" >> $O/INVALID; continue; }
    ST=$STK; HD=$HDI; SC=$O/img/${C}_stockcopy; HC=$O/img/${C}_headcopy; [ -f $SC ] || cp $ST $SC; [ -f $HC ] || cp $HD $HC
  fi
  P=$O/s${C}_${T}_${B##*_s}; mkdir -p $P; cp $LED $P/ledger.tsv; cp ${LED%.tsv}_h.tsv $P/ledger_h.tsv
  echo "type=$C/$T trials=@N@ ledger=$LED" > $P/info.txt
  leg() { SIDE=$1; NM=$2; SF=$3; SF2=$4
    if [ $SIDE = stock ]; then A=$ST; BB=$SC; LL=$P/ledger.tsv; else A=$HD; BB=$HC; LL=$P/ledger_h.tsv; fi
    (export FNFUZZ_STACKFILL=$SF FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
     [ -n "$SF2" ] && export FNFUZZ_STACKFILL2=$SF2
     if [ $T = imp ]; then export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$F/nargs_$C.tsv; fi
     $BIN $LL $A $BB @N@ > $P/${SIDE}_$NM.out 2> $P/${SIDE}_$NM.err; echo $? > $P/${SIDE}_$NM.rc) }
  for SIDE in stock head; do
    leg $SIDE F0 00000000 ""; leg $SIDE F5 5a5a5a5a ""; leg $SIDE Ff ffffffff ""
    leg $SIDE X05 00000000 5a5a5a5a; leg $SIDE X5f 5a5a5a5a ffffffff
  done
done
touch $O/DONE
echo "$(date "+%b %d %H:%M:%S") @TAG@ done" >> $U/inflight.txt
