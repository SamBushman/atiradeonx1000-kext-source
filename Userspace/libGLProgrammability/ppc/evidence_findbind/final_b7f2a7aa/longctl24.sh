# usage: longctl24.sh SHA - F24 harness (istr text up to 2047 chars). For every long-name spec: stock vs new, stock-copy control (ledger = stock addresses, image = copy of stock), mismatch control, and the MALLOCLOG size proof (the SetName malloc of the looked-up name must be L+1). Run on the G5 from ~/rung3/fnf_F.
SHA=$1; cd $HOME/rung3/fnf_F || exit 1; F=d_f_r1/f13; L=$F/final_$SHA; P=$F; O=$F/ctl3; I=$HOME/rung3/us_$SHA/sbs/libGLProgrammability.dylib; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; CP=$O/stock_copy.dylib; FZ=$PWD/fnfuzz_F24
export FNFUZZ_ALARM_US=30000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv
R() { grep -a "^SPEC \|^DIFF\|^fnfuzz:\|^RESULT" | sed -e "s/ f1=[0-9a-f]*//" -e "s/ | args.*//" | cut -c1-230; }
out=$L/longctl24.log; : > $out
for LEN in 116 117 118 200 501 502 600 1000; do SP=$P/glp_findbind_utab_long$LEN.txt
  echo "== #336 L=$LEN stock vs new" >> $out;       FNFUZZ_GRAPHSPEC=$SP $FZ $O/ub_one.tsv $S $I 200 2>&1 | R >> $out
  echo "== #336 L=$LEN stock-copy control" >> $out; FNFUZZ_GRAPHSPEC=$SP $FZ $O/ub_copy.tsv $S $CP 200 2>&1 | R >> $out
  echo "== #336 L=$LEN mismatch control" >> $out;   FNFUZZ_GRAPHSPEC=$SP $FZ $F/g336/ub2_mis.tsv $S $I 200 2>&1 | R >> $out
  echo "== #336 L=$LEN MALLOCLOG name-buffer malloc sizes (R) [expect $((LEN+1)) present]" >> $out; FNFUZZ_MALLOCLOG=1 FNFUZZ_GRAPHSPEC=$SP $FZ $O/ub_one.tsv $S $I 20 2>&1 | grep -a "^MLOG R malloc" | awk '{print $5}' | sort -n | uniq -c | tr '\n' ';' >> $out; echo >> $out
  echo "   SIZEPROOF L=$LEN: $(FNFUZZ_MALLOCLOG=1 FNFUZZ_GRAPHSPEC=$SP $FZ $O/ub_one.tsv $S $I 20 2>&1 | grep -a '^MLOG R malloc' | awk -v w=$((LEN+1)) '$5==w{c++} END{print (c>0?"OK (":"MISSING (")c+0" mallocs of "w")"}')" >> $out
done
for SP in $P/long_*.txt; do n=`basename $SP .txt`
  LEN=`echo $n | sed -e 's/.*_L//' -e 's/coll//'`; [ -n "$LEN" ] || LEN=0
  echo "== #338 $n stock-copy control" >> $out; FNFUZZ_GRAPHSPEC=$SP $FZ $L/led_copy_long.tsv $S $CP 200 2>&1 | R >> $out
  echo "== #338 $n mismatch control" >> $out;   FNFUZZ_GRAPHSPEC=$SP $FZ $L/led_mis_long.tsv $S $I 200 2>&1 | R >> $out
  echo "   SIZEPROOF $n: $(FNFUZZ_MALLOCLOG=1 FNFUZZ_GRAPHSPEC=$SP $FZ $L/led_new_long.tsv $S $I 20 2>&1 | grep -a '^MLOG R malloc' | awk '{print $5}' | sort -n | uniq -c | tr '\n' ';')  (name length from spec: $(grep -a 'istr 0x00' $SP | tail -1 | awk '{print length($3)}'))" >> $out
done
echo LONGCTLDONE >> $out
