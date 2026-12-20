#!/bin/sh
# usage: sh run.sh   (python3 only). Regenerates records_per_word.tsv and runs the controls. Expected: real run lists the 4 UNRESOLVED words (yylex 1, TIntermAggregate::compileNode 3) and EXIT 1;
# every control adds one or more EA-DIFF words on top of the real run's counts.
mkdir -p ${TMPDIR:-/tmp}/dispchk_$$ ; T=${TMPDIR:-/tmp}/dispchk_$$
gunzip -c inputs/ifd_glprog_old.dis.gz > $T/old.dis; gunzip -c inputs/ifd_glprog_new.dis.gz > $T/new.dis
IN="$T/old.dis $T/new.dis inputs/nm_glprog_old.txt inputs/nm_glprog_new.txt inputs/glprog_old_cc02624b inputs/glprog_new_076704cf inputs/changed_glprog.tsv"
echo "--- real run"; python3 disp_records2.py $IN records_per_word.tsv
for c in "--perturb _eval:0xff84:4" "--perturb __ZN14TGenericLinker14MergeCompilersEi:0x43108:8" "--perturb __ZN12ParseOperand9GetStringEv:0x4de28:-4" "--perturb-slot _eval:0xff84:1"; do
  echo "--- control: $c (must add EA-DIFF words)"; python3 disp_records2.py $IN $T/control.tsv $c; grep -P "\tEA-DIFF\t" $T/control.tsv | cut -f1,2,4,5
done
rm -rf $T
