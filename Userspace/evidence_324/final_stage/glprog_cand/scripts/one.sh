#!/bin/sh
# one.sh KIND(rz|ctx|imp) ID TRIALS  -> runs one ledger row with F's in-process env, fault breadcrumbs to a file
ulimit -u 280; PATH=/usr/local/bin:$PATH
K=$1; ID=$2; N=$3; shift 3
cd $HOME/rung3/fnf_F || exit 1
D=d_inproc/ip_glprogb7_$K; O=$HOME/rung3/gp_g; mkdir -p $O
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib
L=$O/led_${K}_$ID.tsv
if [ ! -f $L ]; then for f in $D/real_g*.tsv $D/real_rem.txt $D/real.tsv; do [ -f $f ] || continue; if awk -F'\t' -v i=$ID '$1==i' $f | grep -q .; then grep '^#' $f > $L; awk -F'\t' -v i=$ID '$1==i' $f >> $L; break; fi; done; fi
export FNFUZZ_STACKFILL=${FILL1:-0} FNFUZZ_STACKFILL2=${FILL2:-5a5a5a5a} FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
[ $K = imp ] && export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv
if [ -n "$GDBCMD" ]; then exec gdb -batch -x $GDBCMD --args ./${FZ:-fnfuzz_F343} $L $ST $GB $N "$@"; fi
exec ./${FZ:-fnfuzz_F343} $L $ST $GB $N "$@"
