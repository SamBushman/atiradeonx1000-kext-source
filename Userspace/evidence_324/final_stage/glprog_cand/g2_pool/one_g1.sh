# one_g1.sh KIND ID TRIAL S|R : gdb fault census of one G1 row under the spec (fork G)
ulimit -u 280; PATH=/usr/local/bin:$PATH
K=$1; ID=$2; T=$3; W=${4:-S}; cd $HOME/rung3/g181_g1 || exit 1
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib
L=one_${K}_$ID.tsv; (grep '^#' led_$K.tsv; awk -F'\t' -v i=$ID '$1==i' led_$K.tsv) > $L
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000
export FNFUZZ_GRAPHSPEC=$PWD/${SPEC:-glp_g1_spec.txt} FNFUZZ_DATA=$PWD/${DATA:-data_glp2_b7.tsv} FNFUZZ_ONE=$W:$T
printf 'set confirm off\nset height 0\nrun\ninfo registers pc r3 r4 r30 r31\nx/4i $pc\ninfo registers r0 r2 r5 r12 lr ctr\nbt 6\nquit\n' > one_$$.gdb
gdb -batch -x one_$$.gdb --args $HOME/rung3/fnf_F/fnfuzz_F343 $L $ST $GB $((T+1)) 2>&1 | tail -n 30
rm -f one_$$.gdb
