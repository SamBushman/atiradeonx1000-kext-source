#!/bin/sh
# run.sh ROWREGEX OUT : emulator prediction (not a credit)
cd ~/g5logs/g181/wt_fix/Userspace/evidence_324/gleng_listexec3_specs_dec28 && python3 gen.py gleng_listexec3.spec && python3 ../spec_lint_dec28/spec_lint.py gleng_listexec3.spec || exit 1
cd ~/g5logs/g181/emu; python3 specdev.py --spec ~/g5logs/g181/wt_fix/Userspace/evidence_324/gleng_listexec3_specs_dec28/gleng_listexec3.spec --ledger ~/g5logs/g181/wt_fix/Userspace/evidence_324/gleng_f277_cov_specs_dec28/ledger126.tsv --corpus gleng --rows "$1" --trials 100 --jobs 4 --out sd_out/$2 --env 'ARENA_KB=256' --blocks-s ~/g5logs/g181/wt_fix/Userspace/evidence_324/gleng_f277_cov_specs_dec28/blocks_h.tsv >/dev/null 2>&1
awk -F'\t' 'NR>1{print $1,$2,"sn="$4,"diffs="$5,"rot_dt="$7,"rotboth="$8,"blocks="$9"/"$10,$11}' sd_out/$2/table.tsv | cut -c1-300
