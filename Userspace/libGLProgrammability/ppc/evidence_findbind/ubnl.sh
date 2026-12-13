cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F18; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; O=d_f_r1/f13/ctl3
export FNFUZZ_ALARM_US=30000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv FNFUZZ_ARENA_KB=512
for SP in glp_findbind_spec.txt glp_findbind_utab_spec.txt; do echo "== no-loop copy (rebuilt 0x41760 patched to b 0x41878: #15 suffix loop skipped) spec $SP"
 FNFUZZ_UTABCLS=1 FNFUZZ_GRAPHSPEC=d_f_r1/f13/$SP $FZ $O/ub_one.tsv $S $O/noloop.dylib 600 > $O/noloop_$SP.full 2>&1; grep -a "^DIFF\|^fnfuzz:\|^RESULT" $O/noloop_$SP.full | sed -e "s/ f1=[0-9a-f]*//" -e "s/ | args.*//" | cut -c1-260; done
echo NLDONE
