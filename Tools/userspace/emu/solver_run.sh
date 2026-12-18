#!/bin/sh
# solver_run.sh ROWNAME TYPE(rz|ctx|imp) SPECFILE DATAFILE|- [TRIALS=20] [MODE real|sc|rot] : one real stock-vs-head differential run of a solver spec (fork F, Dec 18).
# Modeled on g3run.sh (Userspace/evidence_solo_dec15/g3_always_signal_dec17). Run ON THE G5, only when the coordinator says it is free. SPECFILE/DATAFILE are looked up in $SPECDIR
# (default ~/rung3/fnf_F/d_solver/specs = Userspace/proof_inputs/solver_specs/*.spec|*.data copied there). MODE sc = stock vs a byte copy of stock (must differ 0), rot = rotated rebuilt offsets (must differ).
# Output: d_solver/out/<row>.<mode>.out/.err/.tsv ; the one-line digest of AT/DT lines is printed.
ulimit -u 280
cd $HOME/rung3/fnf_F || exit 1
N=$1; T=$2; SP=$3; DF=$4; TR=${5:-20}; M=${6:-real}
SPECDIR=${SPECDIR:-$HOME/rung3/fnf_F/d_solver/specs}; O=d_solver/out; mkdir -p $O
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib; SC=$PWD/d_ctl/stock_copy.dylib
L=d_inproc/ip_glprogb7_$T/real.tsv
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
export FNFUZZ_GRAPHSPEC=$SPECDIR/$SP FNFUZZ_ARENA_KB=512
[ "$DF" != "-" ] && export FNFUZZ_DATA=$SPECDIR/$DF
[ $T = imp ] && export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv
grep '^#' $L > $O/$N.$M.tsv
case $M in
 real) awk -F'\t' -v n=$N '$2==n' $L >> $O/$N.$M.tsv; img=$GB;;
 sc) (grep '^#anchor' $L | awk 'BEGIN{OFS="\t"}{$4=$3;print}'; awk -F'\t' -v n=$N 'BEGIN{OFS="\t"} $2==n{$4=$3;print}' $L) > $O/$N.$M.tsv; img=$SC;;
esac
${FNFUZZ_BIN:-./fnfuzz_F347} $O/$N.$M.tsv $ST $img $TR $N > $O/$N.$M.out 2> $O/$N.$M.err
grep -a "^AT\|^DT" $O/$N.$M.out | sed 's/.*stock st=\([0-9]*\) r3=\([0-9a-f]*\).*rebuilt st=\([0-9]*\) r3=\([0-9a-f]*\).*/\1 \3/' | sort | uniq -c | tr '\n' ';'; echo; grep -a "SPEC" $O/$N.$M.err | head -2
