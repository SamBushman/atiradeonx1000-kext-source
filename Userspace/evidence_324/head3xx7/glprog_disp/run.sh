#!/bin/sh
# usage: sh run.sh   (from this directory; python3 only). Rebuilds the per-word records and the negative control.
set -e
mkdir -p /tmp/dispchk_$$ ; T=/tmp/dispchk_$$
gunzip -c inputs/ifd_glprog_old.dis.gz > $T/old.dis; gunzip -c inputs/ifd_glprog_new.dis.gz > $T/new.dis
python3 disp_records.py $T/old.dis $T/new.dis inputs/nm_glprog_old.txt inputs/nm_glprog_new.txt inputs/glprog_old_cc02624b inputs/glprog_new_076704cf inputs/changed_glprog.tsv records_per_word.tsv
echo "--- negative control (a displacement altered by +4 in _eval at new 0xff84): must FAIL"
python3 disp_records.py $T/old.dis $T/new.dis inputs/nm_glprog_old.txt inputs/nm_glprog_new.txt inputs/glprog_old_cc02624b inputs/glprog_new_076704cf inputs/changed_glprog.tsv control_perturbed.tsv --perturb _eval:0xff84:4 || echo "control FAILED as required (rc=$?)"
rm -rf $T
