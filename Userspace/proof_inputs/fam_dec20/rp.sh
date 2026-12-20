#!/bin/sh
# rp.sh ROW CHUNK 'ctx-lines' 'types' : rowfix + typecheck + specdev(50 trials) ; prints table row + first fault
SCR=/tmp/claude-1000/-var-home-sam/825cd26b-b335-442f-b091-5a5b21db0d9c/scratchpad; D=$HOME/wt_perf_p2/Userspace/proof_inputs/fam_dec20
python3 $D/rowfix.py $D/fam_gleng_exec_$2.spec $SCR/rf_$1.spec $1 "$3" "$4" 2>/dev/null && python3 $D/typecheck.py $SCR/rf_$1.spec || exit 1
cd $HOME/g5logs/g181/emu && timeout 250 python3 specdev.py --corpus gleng --spec $SCR/rf_$1.spec --ledger $HOME/g5logs/g181/emu/f2faf/gleng_exec594.tsv --rows "^$1\$" --trials 50 --jobs 4 --out $SCR/sd_rf_$1 --env 'ARENA_KB=320' >/dev/null 2>&1
cut -f1,2,4,9,10,12 $SCR/sd_rf_$1/table.tsv | tail -1
