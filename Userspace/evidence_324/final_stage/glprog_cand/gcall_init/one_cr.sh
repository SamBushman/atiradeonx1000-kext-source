# one_cr.sh TRIAL S|R : gdb fault census of one constructReplicate trial (gcall spec)
ulimit -u 280; PATH=/usr/local/bin:$PATH; T=$1; W=${2:-S}; cd $HOME/rung3/g181_g1 || exit 1
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=${GBIMG:-$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib}
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000
export FNFUZZ_GRAPHSPEC=$PWD/${SPEC:-glp_gcall_spec.txt} FNFUZZ_DATA=$PWD/${DATA:-data_g2.tsv} FNFUZZ_ONE=$W:$T
(grep '^#' led_cr.tsv; awk -F'\t' '$2=="TPPStreamCompiler__constructReplicate"' led_cr.tsv; awk -F'\t' '$2=="_PPStreamCreate"' led_cr.tsv) > one_cr_$$.tsv
printf 'set confirm off\nset height 0\nrun\ninfo registers pc r3 r9 r10 r11\nx/4i $pc\ninfo registers r0 r2 r5 r12 lr ctr\nbt 6\nquit\n' > one_$$.gdb
gdb -batch -x one_$$.gdb --args ./fnfuzz_gcall one_cr_$$.tsv $ST $GB 3 2>&1 | tail -n 32
rm -f one_$$.gdb one_cr_$$.tsv
