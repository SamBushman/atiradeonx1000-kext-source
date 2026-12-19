# fork H: mutated-stock-copy rotated controls for the 14 still-undiscriminated out13 rows (mut14.txt): mode mut = stock vs a MUTATED copy of stock at stock offsets (image md5s in mut_rows.tsv); mutB = first word of the TESTED BLOCK replaced by `li r3,0x5a5a`; mutE (only if mutB shows 0 DT) = function entry replaced by `li r3,0x5a5a; blr`. 100 trials, cov8, ONE parent, own watchdog. Start ONLY when G5 has a free parent slot (cap 3) and the coordinator/G say so.
cd $HOME/rung3/fnf_F
sh watchdog_h.sh $$ > watchdog_h29.log 2>&1 &
WD=$!
. ./cmdlib.sh
export SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_v8 BIN=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov8
[ "$(md5 -q $BIN)" = 41b72c5b728a69bdcf65c38ea0378ac5 ] || { echo WRONG BINARY > d_solver/INVALID29; exit 1; }
mkdir -p d_solver/out_mut
dt() { _n=$(grep -ac '^DT' "$1" 2>/dev/null); echo ${_n:-0}; }
while IFS="	" read row addr typ cmd mb me key; do
  [ -f d_solver/out_mut/$key.done ] && continue
  for K in B E; do
    IMG=$HOME/rung3/fnf_F/d_ctl/mut/$key.mut$K.dylib
    C=$(echo "$cmd" | sed 's#FNFUZZ_BIN=[^ ]* ##; s# [0-9][0-9]*$# 100#')
    export MUTIMG=$IMG
    eval "$C mut" > d_solver/out_mut/$key.mut$K.digest 2>&1
    for e in out err tsv; do mv d_solver/out/$row.mut.$e d_solver/out_mut/$key.mut$K.$e 2>/dev/null; done
    n=$(dt d_solver/out_mut/$key.mut$K.out)
    echo "$row $addr mut$K md5=$(md5 -q $IMG) DT=$n TRIALS=$(count_trials d_solver/out_mut/$key.mut$K.out)" >> d_solver/out_mut/progress.txt
    [ "$n" -gt 0 ] && break
  done
  touch d_solver/out_mut/$key.done
done < cmds_mut.tsv
kill $WD
