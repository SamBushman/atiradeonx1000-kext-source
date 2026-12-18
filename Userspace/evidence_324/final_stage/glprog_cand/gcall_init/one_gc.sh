# one_init.sh FUNC TRIAL S|R : gdb fault census of one trial of FUNC under the init spec (fork G); env SPEC LED
ulimit -u 280; PATH=/usr/local/bin:$PATH; F=$1; T=$2; W=${3:-S}; cd $HOME/rung3/g181_g1 || exit 1
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=${GBIMG:-$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib}
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000
if [ "$IMP" = 1 ]; then export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$HOME/rung3/fnf_F/nargs_glprog.tsv; fi
export FNFUZZ_GRAPHSPEC=$PWD/${SPEC:-glp_yy2_spec.txt} FNFUZZ_DATA=$PWD/${DATA:-data_g2.tsv} FNFUZZ_ONE=$W:$T
L=${LED:-led_yy.tsv}; (grep '^#' $L; awk -F'\t' -v f=$F '$2==f' $L; awk -F'\t' -v f=$F '$2!=f && !/^#/' $L) > one_i_$$.tsv
printf 'set confirm off\nset height 0\nrun\ninfo registers pc r3 r9 r10 r11\nx/4i $pc\ninfo registers r0 r2 r5 r12 lr ctr\nbt 8\nquit\n' > one_$$.gdb
gdb -batch -x one_$$.gdb --args ${FB:-./fnfuzz_gcall2} one_i_$$.tsv $ST $GB 3 2>&1 | tail -n 30
rm -f one_$$.gdb one_i_$$.tsv
