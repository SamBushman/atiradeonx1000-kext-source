# usage: fi_run.sh TAG TRIALS [RUNINIT]   -> ~/rung3/fnf_C/fi_TAG_N.full
cd $HOME/rung3/fnf_C
S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; P=$HOME/rung3/us_$1/sbs/libGLProgrammability.dylib
export FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=gld_nargs.tsv FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=glp_flattenif_spec.txt FNFUZZ_ARENA_KB=512 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_FLOATARGS=0 FNFUZZ_NANCANON=1 FNFUZZ_ALARM_US=5000000
[ -n "$3" ] && export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1
./fnfuzz_322 fi_$1.tsv $S $P $2 < /dev/null > fii_$1_$2_$3.full 2>&1
grep -a "^DIFF\|^RESULT\|^fnfuzz:\|UNINIT\|^RUN\|^IMP\|^UNINF" fii_$1_$2_$3.full | cut -c1-330
