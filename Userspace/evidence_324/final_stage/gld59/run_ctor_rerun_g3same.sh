#!/bin/sh
# waits for run_dtor_v1.sh (parent cap 3), then reruns the empty same-copy control g3 value 0 of run_ctor_v2.sh
ulimit -u 280; U=$HOME/rung3; D=$U/gld59; O=$D/out_ctor
while [ ! -f $D/out_dtor/all.done ]; do sleep 30; done
cd $D; S=$U/proof_h/stockcopy_gld; B=$U/g181_g1/fnfuzz_stubfn_cov2
mv $O/g3.0.same.out $O/g3.0.same.out.empty_run1; mv $O/g3.0.same.err $O/g3.0.same.err.run1 2>/dev/null
env FNFUZZ_STUBFN="12379c=12379c:0" FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$D/gld_ctor_v2.spec FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 $B $O/g3.same.tsv $S $O/stockcopy2 100 > $O/g3.0.same.out 2> $O/g3.0.same.err; echo $? > $O/g3.0.same.rc2
touch $O/g3_same_rerun.done
