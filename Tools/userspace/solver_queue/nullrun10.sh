#!/bin/sh
# fork H: directed arg0==NULL batch runs (coordinator Dec 18) on cov10 (MAPZERO_ALL + PAGE0DIGEST), normal batch form: 100 trials, stock twice + rebuilt, real(head)/sc/rot. arg0 NULL ~50% via nullarg_glprog.spec. Run ON the G5 as the single parent. usage: nullrun10.sh LIST(name type)
cd $HOME/rung3/fnf_F || exit 1
export BIN=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov10 SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_null O=d_solver/out
[ "$(md5 -q $BIN)" = d83225507d479dd251826c241173e69a ] || { echo "WRONG BINARY" > d_solver/INVALID; exit 1; }
OD=d_solver/out_null10; mkdir -p $OD
printf 'binary %s md5 d83225507d479dd251826c241173e69a\nimage us_d230ada0/sbs md5 %s\nstock %s\n' "$BIN" "$(md5 -q $HOME/rung3/us_d230ada0/sbs/libGLProgrammability.dylib)" "$(md5 -q /Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib)" > $OD/identity.txt
export DYLD_BIND_AT_LAUNCH=1 FNFUZZ_MAPZERO=0 FNFUZZ_MAPZERO_ALL=1 FNFUZZ_PAGE0DIGEST=1
while read name typ; do
  for M in real sc rot; do
    extra=""; [ $M != real ] && extra=" $M"
    eval "sh solver_run_d230s.sh $name $typ nullarg_glprog.spec - 100$extra" > $OD/$name.$M.digest 2>&1
    for e in out err tsv; do mv d_solver/out/$name.$M.$e $OD/$name.$M.$e 2>/dev/null; done
    echo "$name $M DT=$(grep -ac '^DT' $OD/$name.$M.out) AT=$(grep -ac '^AT' $OD/$name.$M.out) dig: $(cat $OD/$name.$M.digest | tr '\n' ' ' | cut -c1-120)" >> $OD/progress.txt
  done
done < "$1"
