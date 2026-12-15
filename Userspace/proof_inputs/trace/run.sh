#!/bin/sh
# trace_head/run.sh - F's unicorn trace census (ea_heap mode) re-run on the HEAD images (fork H)
cd ~/g5logs/proof_ledger/wt; export PYTHONPATH=Tools/userspace/emu:$HOME/g5logs/proof_ledger/wt/.pylib; D=$HOME/g5logs/proof_ledger; G=$HOME/g5logs/fnf_237
export TD_ENTRYARGS=1 TD_HEAP=1 TD_REPAIR=12
for p in "ga GA ATIRadeonX1000GA" "va VA ATIRadeonX1000VADriver"; do set -- $p
  TD_ARITY_FILE=$G/v24/arity_$1.tsv python3 Tools/userspace/emu/trace_diff.py $D/data/stock/${1}_$(case $1 in ga) echo ATIRadeonX1000GA;; va) echo ATIRadeonX1000VADriver;; esac) $D/data/head/$2 $D/trace_head/ledger_emu_$1_head.tsv --all 16 --fuzz 150 --procs 12 --out $D/trace_head/census_head_$1.tsv --symmap $HOME/g5logs/us_images/$1_link/symbol_map.tsv --nm $D/data/nm/$2.nm --funcs Userspace/$3/ppc/ledger.tsv --nargs $G/v7/$1_nargs_all.tsv > $D/trace_head/census_head_$1.log 2>&1
  echo done > $D/trace_head/$1.done
done
