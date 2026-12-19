#!/bin/sh
# fork H (coordinator Dec 18 21:2x): which side reads uninitialised stack in the 5 stock-hangs-at-fill-5a rows. Real mode, 5 trials, cov8 binary, own out dir.
# cfgA: STACKFILL=0 STACKFILL2=5a (as in chain28: stock run1@0, stock run2@5a, rebuilt@0)   cfgB: STACKFILL=5a STACKFILL2=0 (stock run1@5a, stock run2@0, rebuilt@5a)   cfgC: both 5a
cd $HOME/rung3/fnf_F || exit 1
. ./cmdlib.sh
O=d_solver/out_fill; mkdir -p $O
grep -E "^(_PPStreamChunkListGetStream|check_exception_spec)	(97b82388|97b8239c|97b823a4|97b823c0|97c1990c)" cmds_fd.tsv > $O/rows.tsv
for cfg in A B C; do
 case $cfg in A) s1=0; s2=5a5a5a5a;; B) s1=5a5a5a5a; s2=0;; C) s1=5a5a5a5a; s2=5a5a5a5a;; esac
 while IFS="	" read row addr typ nm cmd cls; do
  SC=$(build_cmd "$cmd" 5 | sed 's#solver_run_d230s.sh#solver_run_d230f.sh#')
  mkdir -p $O/$cfg
  FNFUZZ_BIN= SF1=$s1 SF2=$s2 OUTD=$O/$cfg SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_fd BINX=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov8 eval "$SC" > $O/$cfg/$row.$addr.digest 2>&1
  echo "cfg $cfg $row $addr done" >> $O/progress.txt
 done < $O/rows.tsv
done
: > $O/ALL.done
