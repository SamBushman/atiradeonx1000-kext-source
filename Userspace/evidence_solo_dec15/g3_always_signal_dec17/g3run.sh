# g3run.sh ROWNAME TRIALS [MODE real|sc|rot] : one-row run on G5 with the G3 spec (in-process)
ulimit -u 280
cd $HOME/rung3/fnf_F || exit 1
N=$1; TR=$2; M=${3:-real}; T=${4:-rz}
O=d_g3; mkdir -p $O
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_b7f2a7aa/sbs/libGLProgrammability.dylib; SC=$PWD/d_ctl/stock_copy.dylib
L=d_inproc/ip_glprogb7_$T/real.tsv
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000 FNFUZZ_GRAPHSPEC=$PWD/d_g3/glp_g3_spec.txt
export FNFUZZ_ARENA_KB=${ARENA_KB:-0}; [ "$FNFUZZ_ARENA_KB" = 0 ] && unset FNFUZZ_ARENA_KB
[ $T = imp ] && export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv
grep '^#' $L > $O/$N.$M.tsv
case $M in
 real) awk -F'\t' -v n=$N '$2==n' $L >> $O/$N.$M.tsv; img=$GB;;
 sc) (echo "#anchor	_AddAtom	97b85cd8	97b85cd8"; awk -F'\t' -v n=$N 'BEGIN{OFS="\t"} $2==n{$4=$3;print}' $L) > $O/$N.$M.tsv; img=$SC;;
 rot) (grep '^#' $L; awk -F'\t' -v n=$N -v p=$5 'BEGIN{OFS="\t"} NR==FNR{if($1==p)o=$4;next} $2==n{$4=o;print}' $L $L) > $O/$N.$M.tsv; img=$GB;;
esac
[ -n "$RC" ] && awk -F"\t" -v rc=$RC 'BEGIN{OFS="\t"} /^#/{print;next}{$7=rc;print}' $O/$N.$M.tsv > $O/$N.$M.tsv2 && mv $O/$N.$M.tsv2 $O/$N.$M.tsv
./fnfuzz_F343 $O/$N.$M.tsv $ST $img $TR $N > $O/$N.$M.out 2> $O/$N.$M.err
grep -a "^AT\|^DT" $O/$N.$M.out | sed 's/.*stock st=\([0-9]*\) r3=\([0-9a-f]*\).*rebuilt st=\([0-9]*\) r3=\([0-9a-f]*\).*/\1 \3/' | sort | uniq -c | tr '\n' ';'; echo; grep -a "SPEC" $O/$N.$M.err | head -2
