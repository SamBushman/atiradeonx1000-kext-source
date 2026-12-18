#!/bin/sh
# fork H: directed arg0==NULL run (coordinator Dec 18) for the glprog rows with a stock r3==0 entry test. Per function and mode (real=head sbs image, sc=stock byte copy, rot=rotated), 40 single-trial forks (FNFUZZ_ONERUN, MAPZERO, PAGE0DUMP, DYLD_BIND_AT_LAUNCH), arg0 NULL ~50% of trials. usage: nullrun_glprog.sh LIST(name type)   run ON the G5 as the single parent.
cd $HOME/rung3/fnf_F || exit 1
export BIN=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov9 SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_null O=d_solver/out
[ "$(md5 -q $BIN)" = 55d3162c8bb5e63a2cf2a9fe86a0f1b4 ] || { echo "WRONG BINARY" > d_solver/INVALID; exit 1; }
OD=d_solver/out_null; mkdir -p $OD
printf 'binary %s md5 55d3162c8bb5e63a2cf2a9fe86a0f1b4\nimage us_d230ada0/sbs md5 %s\nstock %s\n' "$BIN" "$(md5 -q $HOME/rung3/us_d230ada0/sbs/libGLProgrammability.dylib)" "$(md5 -q /Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib)" > $OD/identity.txt
while read name typ; do
  for M in real sc rot; do
    n=0; : > $OD/$name.$M.txt
    while [ $n -lt 40 ]; do
      export DYLD_BIND_AT_LAUNCH=1 FNFUZZ_PAGE0DUMP=1 FNFUZZ_MAPZERO=0 FNFUZZ_ONERUN=1 FNFUZZ_ONE=S:$n
      extra=""; [ $M != real ] && extra=" $M"
      eval "sh solver_run_d230s.sh $name $typ nullarg_glprog.spec - 40$extra" > $OD/one.dig 2>&1; rc=$?
      { echo "T$n rc=$rc"; grep -a "PAGE0\|trial $n[: ]" d_solver/out/$name.$M.out d_solver/out/$name.$M.err | sed 's/fault_pc.*//' | cut -c1-260; } >> $OD/$name.$M.txt
      n=$((n+1))
    done
    unset FNFUZZ_PAGE0DUMP FNFUZZ_MAPZERO FNFUZZ_ONERUN FNFUZZ_ONE
    for e in out err tsv; do mv d_solver/out/$name.$M.$e $OD/$name.$M.last.$e 2>/dev/null; done
  done
  echo "done $name" >> $OD/progress.txt
done < "$1"
