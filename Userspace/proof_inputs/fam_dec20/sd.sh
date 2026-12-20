#!/bin/sh
# sd.sh FAMILY [TRIALS] [LEDGER]: run G's specdev on fam_gld_FAMILY.spec; prints verdict counts + top first-fault sites. Output in $SCR/sd_FAMILY.
F=$1; T=${2:-50}; SCR=/tmp/claude-1000/-var-home-sam/825cd26b-b335-442f-b091-5a5b21db0d9c/scratchpad
L=${3:-$HOME/g5logs/proof_ledger/h7/x597vk/ledger.tsv}
cd $HOME/g5logs/g181/emu && python3 specdev.py --corpus gld --spec $HOME/wt_perf_p2/Userspace/proof_inputs/fam_dec20/fam_gld_$F.spec --ledger $L --trials $T --jobs 12 --out $SCR/sd_$F --env 'ARENA_KB=160' >/dev/null 2>&1
head -6 $SCR/sd_$F/summary.txt | grep -v '^cmd'
awk -F'\t' 'NR>1 && $2=="LOW-INFORMATIVE"{print $12}' $SCR/sd_$F/table.tsv | sed 's/trial [0-9]* //' | cut -c1-70 | sort | uniq -c | sort -rn | head -8
