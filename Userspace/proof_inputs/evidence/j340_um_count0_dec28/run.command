#!/bin/sh
# fork H j340: native count=0 test for #396 (G binary issue_um_count0 ca2af6b0...), 9 cases each its own process under a perl alarm 20 s; HEAD (rebuilt driver installed) only
O=$HOME/rung3/gld6/um_count0; mkdir -p $O; B=$HOME/rung3/g181_g1/issue_um_count0
for n in 2 3 4; do for m in imm compile compexec; do
  perl -e 'alarm 20; exec @ARGV' $B $n $m > $O/n${n}_$m.out 2>&1; echo $? > $O/n${n}_$m.rc
done; done
touch $O/DONE
