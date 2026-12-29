#!/bin/sh
# usage: run_leaf.sh SPEC ID PARTNERID TAG  (gleng ledger rows from ledger_retype38.tsv; blocks from leaf7_blocks_all.tsv; env ARENA 256)
D=$HOME/g5logs/g181/wt_fix/Userspace/evidence_324/gle_leaf7_dec28; E=$HOME/g5logs/g181/emu; L=$D/../gle_retype38_dec28/ledger_retype38.tsv
{ head -1 $L; grep -P "^$2\t" $L; grep -P "^$3\t" $L; } > $D/lg_$4.tsv
[ -n "$PCOVR" ] && awk -F"\t" -v OFS="\t" -v id=$2 -v pc=$PCOVR '$1==id{$6=pc}1' $D/lg_$4.tsv > $D/l.tmp && mv $D/l.tmp $D/lg_$4.tsv
grep -P "^$2\t" $D/leaf7_blocks_all.tsv > $D/bl_$4.tsv; [ -n "$BLK" ] && echo "$BLK" > $D/bl_$4.tsv
cd $E; python3 specdev.py --spec $1 --ledger $D/lg_$4.tsv --corpus gleng --trials 300 --jobs 1 --out sd_out/$4 --env "FLOATARGS PROFILE_GRAPH ARENA_KB=256" --blocks-s $D/bl_$4.tsv >/dev/null 2>&1; cut -f1-11 sd_out/$4/table.tsv | sed -n 2p
