#!/bin/sh
# usage: run.sh SPEC ROWID PARTNERID TAG
D=$HOME/g5logs/g181/wt_fix/Userspace/evidence_324/gld_loops_dec28/gap2_dec28; E=$HOME/g5logs/g181/emu; L=$D/../ledger_gld_loops.tsv
{ head -1 $D/../ledger_rw_PackState__reset.tsv; grep -P "^$2\t" $L; grep -P "^$3\t" $L; } > $D/ledger_$4.tsv
[ -n "$PCOVR" ] && awk -F"\t" -v OFS="\t" -v id=$2 -v pc=$PCOVR '$1==id{$6=pc}1' $D/ledger_$4.tsv > $D/l.tmp && mv $D/l.tmp $D/ledger_$4.tsv
grep -P "^$2\t" $D/../blocks_gld_loops.tsv > $D/blocks_$4.tsv
cd $E; python3 specdev.py --spec $1 --ledger $D/ledger_$4.tsv --corpus gld --trials 300 --jobs 1 --out sd_out/$4 --env "${ENVS:-FLOATARGS PROFILE_GRAPH}" --blocks-s $D/blocks_$4.tsv >/dev/null 2>&1; cut -f1-11 sd_out/$4/table.tsv | sed -n 2p
