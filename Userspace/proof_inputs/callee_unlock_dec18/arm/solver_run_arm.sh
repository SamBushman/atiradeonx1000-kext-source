# solver_run_arm.sh = solver_run_h354.sh + ARM_STOCK/ARM_SC overrides for forced-arm runs (fork F, Dec 19)
#!/bin/sh
# solver_run_h354.sh (BIN default fnfuzz_stubfn; modes real|sc|rot) -- fork H, from solver_run_d230.sh (fork H copy: head = us_b27c03f7 glprog md5 d485e1f5, listing remapped by nm) of solver_run.sh ROWNAME TYPE(rz|ctx|imp) SPECFILE DATAFILE|- [TRIALS=20] [MODE real|sc|rot] : one real stock-vs-head differential run of a solver spec (fork F, Dec 18).
# Modeled on g3run.sh (Userspace/evidence_solo_dec15/g3_always_signal_dec17). Run ON THE G5, only when the coordinator says it is free. SPECFILE/DATAFILE are looked up in $SPECDIR
# (default ~/rung3/fnf_F/d_solver/specs = Userspace/proof_inputs/solver_specs/*.spec|*.data copied there). MODE sc = stock vs a byte copy of stock (must differ 0), rot = rotated rebuilt offsets (must differ).
# Output: d_solver/out/<row>.<mode>.out/.err/.tsv ; the one-line digest of AT/DT lines is printed.
ulimit -u 280
BIN=${FNFUZZ_BIN:-${BIN:-$HOME/rung3/g181_g1/fnfuzz_stubfn}}
cd $HOME/rung3/fnf_F || exit 1
N=$1; T=$2; SP=$3; DF=$4; TR=${5:-20}; M=${6:-real}
SPECDIR=${SPECDIR:-$HOME/rung3/fnf_F/d_solver/specs}; O=d_solver/out; mkdir -p $O
ST=${ARM_STOCK:-/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib}; GB=$HOME/rung3/us_b27c03f7/sbs/libGLProgrammability.dylib; SC=${ARM_SC:-$PWD/d_ctl/stock_copy.dylib}
L=d_inproc/ip_glprogh354_$T/real.tsv
[ -f d_solver/alias.map ] && { awk -F'\t' 'BEGIN{OFS="\t"} NR==FNR{a[$1]=$2;next} /^#/{print;next} {if($2 in a)$2=a[$2]; print}' d_solver/alias.map $L > $O/$N.alias.tsv && L=$O/$N.alias.tsv; }   # fork H Dec 18: fnfuzz rejects ledger names >=96 chars; d_solver/alias.map (F) maps long names to LNnnn, so a row is addressed by its LN alias
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
[ "$SP" != "-" ] && export FNFUZZ_GRAPHSPEC=$SPECDIR/$SP
export FNFUZZ_ARENA_KB=512
[ "$DF" != "-" ] && export FNFUZZ_DATA=$SPECDIR/$DF
[ $T = imp ] && export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv
[ "$M" = sc ] && [ -n "$FNFUZZ_STUBFN" ] && FNFUZZ_STUBFN=$(echo "$FNFUZZ_STUBFN" | sed 's/\([0-9a-fA-F][0-9a-fA-F]*\)=[0-9a-fA-F][0-9a-fA-F]*:/\1=\1:/g') && export FNFUZZ_STUBFN   # sc control: the copy lives at stock offsets, so RADDR := SADDR (fork H fix: head RADDR left the copy un-stubbed and the control differed 100/100)
[ "$M" = sc ] && [ "$DF" != "-" ] && awk -F"\t" 'BEGIN{OFS="\t"}{print $1,$2,$2}' $SPECDIR/$DF > $O/$N.sc.data && export FNFUZZ_DATA=$PWD/$O/$N.sc.data   # sc control: data cell of the copy = stock cell (copy lives at stock offsets); head rb address left the copy uninitialised and the control differed (InitializeGlobalPools)
grep '^#' $L > $O/$N.$M.tsv
case $M in
 rot) (grep '^#anchor' $L; awk -F'\t' -v n=$N -v K=${ROTK:-1} -v P=${ROTNAME:-} 'BEGIN{OFS="\t"} /^#/{next} {k++; r[k]=$0; nme[k]=$2; ad[k]=$4} END{for(i=1;i<=k;i++) if(nme[i]==n){j=((i+K-1)%k)+1; if(P!="") for(q=1;q<=k;q++) if(nme[q]==P) j=q; m=split(r[i],a,"\t"); a[4]=ad[j]; s=a[1]; for(c=2;c<=m;c++) s=s"\t"a[c]; print s}}' $L) >> $O/$N.$M.tsv; img=$GB;;
 real) awk -F'\t' -v n=$N '$2==n' $L >> $O/$N.$M.tsv; img=$GB;;
 sc) (grep '^#anchor' $L | awk 'BEGIN{OFS="\t"}{$4=$3;print}'; awk -F'\t' -v n=$N 'BEGIN{OFS="\t"} $2==n{$4=$3;print}' $L) > $O/$N.$M.tsv; img=$SC;;
esac
$BIN $O/$N.$M.tsv $ST $img $TR $N > $O/$N.$M.out 2> $O/$N.$M.err
grep -a "^AT\|^DT" $O/$N.$M.out | sed 's/.*stock st=\([0-9]*\) r3=\([0-9a-f]*\).*rebuilt st=\([0-9]*\) r3=\([0-9a-f]*\).*/\1 \3/' | sort | uniq -c | tr '\n' ';'; echo; grep -a "SPEC" $O/$N.$M.err | head -2
