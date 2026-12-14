# hist.sh ROW LEDGERSUB(rz|ctx|imp) ARGIDX(1=r3,2=r4,..)
cd $HOME/rung3/fnf_F/d_gsub; row=$1; L=$2; ai=$3
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_ALARM_US=30000000 FNFUZZ_VERBOSE=1 FNFUZZ_DUMPALL=1 FNFUZZ_LISTDIFFS=1
S=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; B=$HOME/rung3/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed
[ $L = imp ] && export FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$HOME/rung3/fnf_F/nargs_gld.tsv
mkdir -p dh; { head -1 sub_${L}_h.tsv; grep -a "	$row	" sub_${L}_h.tsv; } > dh/led_$row.tsv
for m in plain nan; do
  if [ $m = nan ]; then export FNFUZZ_NANMODE=1; T=50; else unset FNFUZZ_NANMODE; T=150; fi
  rm -f dh/$row.$m.*; FNFUZZ_DUMPARENA=$PWD/dh/$row.$m ../fnfuzz_F dh/led_$row.tsv $S $B $T > dh/$row.$m.out 2>&1
  echo "== $row $m: $(grep -a "^DIFF" dh/$row.$m.out | wc -l) DIFF line; differing trials: $(ls dh/$row.$m.t*.S 2>/dev/null | wc -l)"
  grep -a "^DT $row" dh/$row.$m.out | sed "s/^DT [^ ]* *trial \([0-9]*\) mode.*args \(.*\)/\1 \2/" | while read t a1 a2 a3 a4 a5 rest; do
    eval "bp=\$a$ai"; base=`expr \`printf "%d" 0x$bp\` - 1342177280`
    cmp -l dh/$row.$m.t$t.S dh/$row.$m.t$t.R | awk -v b=$base "{printf \"%d:%x:%s/%s\n\", \$1-1-b, \$1-1-b, \$2, \$3}"
  done | sort | uniq -c | sort -rn | head -12
done
