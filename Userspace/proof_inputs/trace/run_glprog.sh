#!/bin/sh
# F's unicorn census (ea mode) of libGLProgrammability re-run on the HEAD image (fork H)
cd ~/g5logs/proof_ledger/wt; export PYTHONPATH=Tools/userspace/emu:$HOME/g5logs/proof_ledger/wt/.pylib; D=$HOME/g5logs/proof_ledger; G=$HOME/g5logs/fnf_237
export TD_ENTRYARGS=1 TD_HEAP=1 TD_REPAIR=12 TD_ARITY_FILE=$G/v24/arity_glprog.tsv
while [ ! -f $D/trace_head/va.done ]; do sleep 20; done
for k in emu rz ic; do
  python3 Tools/userspace/emu/trace_diff.py $D/data/stock/libGLProgrammability.dylib $D/data/head/libGLProgrammability.dylib $D/trace_head/ledger_glprog_${k}_head.tsv --all 16 --fuzz 150 --procs 20 --out $D/trace_head/census_head_glprog_$k.tsv --symmap $G/v9/glprog_link/symbol_map.tsv --nm $D/data/nm/libGLProgrammability.nm --funcs Userspace/libGLProgrammability/ppc/ledger.tsv --nargs $G/v6/glprog_nargs_all.tsv > $D/trace_head/census_head_glprog_$k.log 2>&1
  echo done > $D/trace_head/glprog_$k.done
done
