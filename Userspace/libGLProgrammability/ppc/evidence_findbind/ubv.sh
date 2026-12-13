cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F18; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; B=$HOME/rung3/us_k325/sbs/libGLProgrammability.dylib; O=d_f_r1/f13/ctl3
export FNFUZZ_ALARM_US=30000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv FNFUZZ_ARENA_KB=512
awk -F'\t' '/^#/{print;next} $2=="BindingTable__FindClientUniformBindingLocationByName"' full/full_glprogk325_imp.tsv > $O/ub_one.tsv
echo "== weak spec trial 0 VERBOSE (arena words that differ)"; FNFUZZ_VERBOSE=1 FNFUZZ_GRAPHSPEC=d_f_r1/f13/glp_findbind_spec.txt $FZ $O/ub_one.tsv $S $B 1 2>&1 | grep -a -v "^interposer\|^IMP" | cut -c1-200 | head -60
echo "== utab real with seeds"; FNFUZZ_UTABCLS=1 FNFUZZ_GRAPHSPEC=d_f_r1/f13/glp_findbind_utab_spec.txt $FZ $O/ub_one.tsv $S $B 600 > $O/utab_real2.full 2>&1
grep -a "^DT" $O/utab_real2.full | sed -e 's/.*trial \([0-9]*\) mode.*/\1/' > $O/utab_dt.txt
grep -a "^UTABCLS img R" $O/utab_real2.full | awk '{print $4, $8}' | sort -u > $O/utab_cls.txt
echo UBVDONE
