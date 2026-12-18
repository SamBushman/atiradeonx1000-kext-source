#!/bin/sh
# fork H: fault-site capture for the forced cases whose signal differs (breadcrumb 'W fault <sig> pc <pc> ba <addr> bt...' from fnfuzz_stubfn under FNFUZZ_REPAIR=1; first W line per child = the first fault). Stock first, then rebuilt, per trial.
cd $HOME/rung3/fnf_F || exit 1
export FNFUZZ_REPAIR=1 FNFUZZ_BREADCRUMB=192.168.5.213:9977
for spec in "_InterpreterRasterOpMachine_LogicOp rz forced__InterpreterRasterOpMachine_LogicOp_97bd73fc.spec" "_PPCRuntimeCompilerWritePrologNO rz forced__PPCRuntimeCompilerWritePrologNO_97bdb8c0.spec"; do
  set -- $spec
  sh solver_run_d230s.sh $1 $2 $3 - 20 real > d_solver/out/site_$1.digest 2>&1
done
echo CAPTURE-DONE | nc -u -w1 192.168.5.213 9977
