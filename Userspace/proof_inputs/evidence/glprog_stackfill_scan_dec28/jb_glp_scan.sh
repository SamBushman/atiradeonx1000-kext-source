# jb_glp_scan (fork H Dec 28): STACKFILL exposure scan, libGLProgrammability in-process harness (recipe = j320: stock vs stock-copy, plain, STACKFILL=0 vs 5a5a5a5a, same seeds, credit env of the glprogb7 in-process runs). Rows = strict rows credited by glprogb7_inproc_{rz,ctx,imp}.
export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
ulimit -u 280
U=$HOME/rung3; F=$U/fnf_F; O=$U/gld6/glpscan_@TAG@; mkdir -p $O; L=$U/gld6/glpscan_in
BIN=$F/fnfuzz_F343; ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; SC=$F/d_ctl/stock_copy.dylib
[ "$(md5 -q $SC)" = "$(md5 -q $ST)" ] || { echo "stock copy differs from stock" > $O/INVALID; exit 1; }
cd $F || exit 1
echo "$(date "+%b %d %H:%M:%S") pid=$$ @TAG@ glprog in-process STACKFILL scan (stock vs stock copy, fill 0 vs 5a5a5a5a, N=@N@, rows from glprogb7_inproc credit ledgers, fnfuzz_F343 md5 $(md5 -q $BIN)) adds: first STACKFILL scan of the glprog in-process rows (fork H)" >> $U/inflight.txt
for T in @TYPES@; do
  for LED in $L/${T}_s*.tsv; do
    S=$(basename $LED .tsv); P=$O/s${T}_${S#*_}; mkdir -p $P; cp $LED $P/ledger.tsv
    echo "type=$T trials=@N@ ledger=$LED" > $P/info.txt
    for f in 0 5; do
      if [ $f = 0 ]; then FF=0; else FF=5a5a5a5a; fi
      (export FNFUZZ_STACKFILL=$FF FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
       if [ $T = imp ]; then export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$F/nargs_glprog.tsv; fi
       $BIN $P/ledger.tsv $ST $SC @N@ > $P/F$f.out 2> $P/F$f.err; echo $? > $P/F$f.rc)
    done
  done
done
touch $O/DONE
echo "$(date "+%b %d %H:%M:%S") @TAG@ done" >> $U/inflight.txt
