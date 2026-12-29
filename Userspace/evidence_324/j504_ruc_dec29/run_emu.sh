#!/bin/bash
# usage: run_emu.sh typed_i|typed_v SPEC [TRIALS]
D=$HOME/g5logs/g181/wt_fix/Userspace/evidence_324/j504_ruc_dec29; t=$1; spec=$2; tr=${3:-300}
cd ~/g5logs/g181/emu; export UNCOV_ALL=1
timeout 2400 python3 specdev.py --spec $spec --ledger $D/ledger_j504ruc_$t.tsv --corpus gleng --trials $tr --jobs 8 --out sd_out/j504ruc_$t --env 'FLOATARGS PROFILE_GRAPH ARENA_KB=256 LOWMEM' --blocks-s $D/blocks_j504ruc.tsv >/dev/null 2>&1
grep "^ROW" sd_out/j504ruc_$t/raw.txt | awk '{for(i=1;i<=NF;i++) if($i=="cov_all"||$i=="stock_normal"||$i=="rot_dt"||$i=="inf") printf "%s=%s ",$i,$(i+1); print $2,$3}'
