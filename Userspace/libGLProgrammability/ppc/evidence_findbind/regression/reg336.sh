# usage: reg336.sh NEWSHA  - stock vs old(k325) and stock vs v4 on the subset ledgers (rows touching Binding*/TGenericLinker__/_Sh*/fold/addConstStruct/yy_*/_glpUniform*), per ledger kind
cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F22; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; OLD=$HOME/rung3/us_k325/sbs/libGLProgrammability.dylib; NEW=$HOME/rung3/us_$1/sbs/libGLProgrammability.dylib; P=d_f_r1/f13; O=$P/reg; mkdir -p $O
export FNFUZZ_ALARM_US=30000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1
keep() { grep -a "^DIFF\|^UNINF\|^fnfuzz:\|^RESULT\|^ND " | sed -e "s/ f1=[0-9a-f]*//" -e "s/ | args.*//" | cut -c1-300; }
for L in rz ctx imp; do
  if [ $L = imp ]; then export FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv; else unset FNFUZZ_INTERPOSE FNFUZZ_IMPORT_NARGS; fi
  echo "== $L old"; $FZ $P/sub_$L.tsv $S $OLD 300 2>&1 | keep > $O/${L}_old.txt; tail -2 $O/${L}_old.txt | cut -c1-200
  echo "== $L v4"; $FZ $P/sub_${L}_v4.tsv $S $NEW 300 2>&1 | keep > $O/${L}_v4.txt; tail -2 $O/${L}_v4.txt | cut -c1-200
done
echo REGDONE
