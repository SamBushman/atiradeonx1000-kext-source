#!/bin/sh
# solver_run_gcall_h354.sh = solver_run_h354.sh + HELPERS=file of extra listing rows (gcall callees; if the target row is absent from the listing, e.g. initializeSymbolTable in ctx, it is taken from HELPERS) -- fork F Dec 18.
# solver_run_h354.sh (BIN default fnfuzz_stubfn; modes real|sc|rot) -- fork H, from solver_run_d230.sh (fork H copy: head = us_e0512f27 glprog md5 d485e1f5, listing remapped by nm) of solver_run.sh ROWNAME TYPE(rz|ctx|imp) SPECFILE DATAFILE|- [TRIALS=20] [MODE real|sc|rot] : one real stock-vs-head differential run of a solver spec (fork F, Dec 18).
# Modeled on g3run.sh (Userspace/evidence_solo_dec15/g3_always_signal_dec17). Run ON THE G5, only when the coordinator says it is free. SPECFILE/DATAFILE are looked up in $SPECDIR
# (default ~/rung3/fnf_F/d_solver/specs = Userspace/proof_inputs/solver_specs/*.spec|*.data copied there). MODE sc = stock vs a byte copy of stock (must differ 0), rot = rotated rebuilt offsets (must differ).
# Output: d_solver/out/<row>.<mode>.out/.err/.tsv ; the one-line digest of AT/DT lines is printed.
ulimit -u 280
BIN=${FNFUZZ_BIN:-${BIN:-$HOME/rung3/g181_g1/fnfuzz_stubfn}}
cd $HOME/rung3/fnf_F || exit 1
N=$1; T=$2; SP=$3; DF=$4; TR=${5:-20}; M=${6:-real}
SPECDIR=${SPECDIR:-$HOME/rung3/fnf_F/d_solver/specs}; O=d_solver/out; mkdir -p $O
ST=${ARM_STOCK:-/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib}; GB=$HOME/rung3/us_97d5170e/sbs/libGLProgrammability.dylib; SC=${ARM_SC:-$PWD/d_ctl/stock_copy.dylib}
L=d_inproc/ip_glprogh4_$T/real.tsv
LM=$O/$N.listing; cp $L $LM; if ! awk -F'\t' -v n=$N '$2==n{f=1} END{exit !f}' $L; then awk -F'\t' -v n=$N '$2==n' $HELPERS >> $LM; fi; L=$LM
[ -n "$ROWI" ] && awk -F'\t' -v n=$N 'BEGIN{OFS="\t"} $2==n{$NF="i"} {print}' $L > $L.i && mv $L.i $L   # fork F Dec 19: row type v -> i so r3 (0x4343 = caught) is compared (catch-frame rows)
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=${ALARM_US:-3000000}
[ "$SP" != "-" ] && export FNFUZZ_GRAPHSPEC=$SPECDIR/$SP
export FNFUZZ_ARENA_KB=${FNFUZZ_ARENA_KB:-512}
[ "$DF" != "-" ] && export FNFUZZ_DATA=$SPECDIR/$DF
[ $T = imp ] && export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv
[ "$M" = sc ] && [ -n "$FNFUZZ_STUBFN" ] && FNFUZZ_STUBFN=$(echo "$FNFUZZ_STUBFN" | sed 's/\([0-9a-fA-F][0-9a-fA-F]*\)=[0-9a-fA-F][0-9a-fA-F]*:/\1=\1:/g') && export FNFUZZ_STUBFN   # sc control: the copy lives at stock offsets, so RADDR := SADDR (fork H fix: head RADDR left the copy un-stubbed and the control differed 100/100)
[ "$M" = sc ] && [ "$DF" != "-" ] && awk -F"\t" 'BEGIN{OFS="\t"}{print $1,$2,$2}' $SPECDIR/$DF > $O/$N.sc.data && export FNFUZZ_DATA=$PWD/$O/$N.sc.data   # sc control: data cell of the copy = stock cell (copy lives at stock offsets); head rb address left the copy uninitialised and the control differed (InitializeGlobalPools)
[ "$M" = rot ] && [ -n "$ROTNAME" ] && ! awk -F"\t" -v n="$ROTNAME" '$2==n{f=1} END{exit !f}' $L && { echo "FATAL ROTNAME $ROTNAME not in listing $L" >&2; exit 3; }   # H Dec 19 fail loudly
grep '^#' $L > $O/$N.$M.tsv
case $M in
 rot) (grep '^#anchor' $L; awk -F'\t' -v n=$N -v K=${ROTK:-1} -v P=${ROTNAME:-} 'BEGIN{OFS="\t"} /^#/{next} {k++; r[k]=$0; nme[k]=$2; ad[k]=$4} END{for(i=1;i<=k;i++) if(nme[i]==n){j=((i+K-1)%k)+1; if(P!="") for(q=1;q<=k;q++) if(nme[q]==P) j=q; m=split(r[i],a,"\t"); a[4]=ad[j]; s=a[1]; for(c=2;c<=m;c++) s=s"\t"a[c]; print s}}' $L) >> $O/$N.$M.tsv; img=$GB;;
 real) awk -F'\t' -v n=$N '$2==n' $L >> $O/$N.$M.tsv; img=$GB;;
 sc) (grep '^#anchor' $L | awk 'BEGIN{OFS="\t"}{$4=$3;print}'; awk -F'\t' -v n=$N 'BEGIN{OFS="\t"} $2==n{$4=$3;print}' $L) > $O/$N.$M.tsv; img=$SC;;
esac
case $M in sc) awk -F'\t' -v n=$N 'BEGIN{OFS="\t"} $2!=n{$4=$3;print}' $HELPERS >> $O/$N.$M.tsv;; *) awk -F'\t' -v n=$N '$2!=n' $HELPERS >> $O/$N.$M.tsv;; esac
if [ -n "$CF" ]; then   # fork F Dec 19: catch frame (cov17+): FNFUZZ_CFADDRS = nm vaddrs of ___gxx_personality_v0,___cxa_allocate_exception,___cxa_throw in stock then tested image
  na() { nm "$1" | grep -a " t $2\$" | awk '{print $1}'; }
  [ "$M" = sc ] && CI=$ST || CI=$img
  export FNFUZZ_CFLIB=${CFLIB:-$HOME/rung3/glp354/libcatchframe.dylib}
  export FNFUZZ_CFADDRS=$(na $ST ___gxx_personality_v0),$(na $ST ___cxa_allocate_exception),$(na $ST ___cxa_throw),$(na $CI ___gxx_personality_v0),$(na $CI ___cxa_allocate_exception),$(na $CI ___cxa_throw)
  echo "CFADDRS=$FNFUZZ_CFADDRS" >&2
fi
$BIN $O/$N.$M.tsv $ST $img $TR $N > $O/$N.$M.out 2> $O/$N.$M.err
grep -a "^AT\|^DT" $O/$N.$M.out | sed 's/.*stock st=\([0-9]*\) r3=\([0-9a-f]*\).*rebuilt st=\([0-9]*\) r3=\([0-9a-f]*\).*/\1 \3/' | sort | uniq -c | tr '\n' ';'; echo; grep -a "SPEC" $O/$N.$M.err | head -2
