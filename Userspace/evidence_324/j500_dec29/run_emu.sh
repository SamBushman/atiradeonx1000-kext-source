#!/bin/bash
# usage: run_emu.sh NAME SPEC [TRIALS]  (emulator prediction only)
n=$1; spec=$2; tr=${3:-300}; D=$HOME/g5logs/g181/wt_fix/Userspace/evidence_324/j500_dec29
cd ~/g5logs/g181/emu; export UNCOV_ALL=1
timeout 2400 python3 specdev.py --spec $spec --ledger $D/h7_f500_${n}_ListExec_a/ledger.tsv --corpus gleng --trials $tr --jobs 8 --out sd_out/j500_$n --env 'FLOATARGS PROFILE_GRAPH ARENA_KB=256 LOWMEM' --blocks-s $HOME/g5logs/proof_ledger/h7/g502/jobs/blocks_${n}_ListExec.tsv >/dev/null 2>&1
grep "^ROW _${n}_ListExec" sd_out/j500_$n/raw.txt | awk '{for(i=1;i<=NF;i++) if($i=="cov_s"||$i=="cov_all"||$i=="stock_normal"||$i=="inf") printf "%s=%s ",$i,$(i+1); print}' | cut -c1-200
cut -f11 sd_out/j500_$n/table.tsv | sed -n 2p
