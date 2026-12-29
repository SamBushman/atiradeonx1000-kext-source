#!/bin/bash
# evalpair.sh OUTDIR TAGBASE BLOCKS : pull TAGBASE_a/_b from G5 gleng_pt, eval, cmp, typedcheck, DONE times
O=$1; T=$2; B=$3; rm -rf $O; mkdir -p $O
ssh G5 "cd ~/rung3/gleng_pt; tar cf - ${T}_a ${T}_b" | (cd $O && tar xf - 2>&1 | head -2)
for r in a b; do ssh G5 "ls -l ~/rung3/gleng_pt/${T}_$r/DONE | cut -c32-60; grep \"gleng_pt_spec ${T}_$r \" ~/rung3/inflight.txt | cut -c1-33 | tr \"\\n\" \";\""; echo; done
d=$O/${T}_a; python3 gle_eval.py $d $d/ledger.tsv $B 300 > $d/eval.tsv 2>$d/eval.err; grep -v '^#' $d/eval.tsv | cut -c1-200
for f in head same rot; do cmp -s $O/${T}_a/$f.out $O/${T}_b/$f.out && echo -n "$f=same " || echo -n "$f=DIFF "; done; cat $d/*.rc | tr '\n' ,; echo
grep -v '^#' $d/ledger.tsv | cut -c1-80; python3 typedcheck.py $d/eval.tsv $d/ledger.tsv 2>&1 | tail -1 | cut -c1-200
