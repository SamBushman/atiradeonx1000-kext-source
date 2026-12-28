#!/bin/sh
# sd.sh SPEC ROWREGEX OUT [trials]: emulator coverage prediction (NOT a credit)
python3 ~/g5logs/g181/wt_fix/Userspace/evidence_324/spec_lint_dec28/spec_lint.py "$1" || { echo "LINT FAIL: native fnfuzz would reject this spec"; exit 1; }
cd ~/g5logs/g181/emu; python3 specdev.py --spec $1 --ledger ~/g5logs/g181/wt_fix/Userspace/evidence_324/gleng_f277_cov_specs_dec28/ledger126.tsv --corpus gleng --rows "$2" --trials ${4:-100} --jobs 6 --out sd_out/$3 --env 'ARENA_KB=256' --blocks-s /home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/gleng_f277_cov_specs_dec28/blocks_h.tsv >/dev/null 2>&1
awk -F'\t' 'NR>1{print $1,$2,"stock-normal="$4,"diffs="$5,"same_dt="$6,"rot_dt="$7,"rotboth="$8,"blocks="$9"/"$10,$11}' sd_out/$3/table.tsv | cut -c1-260
