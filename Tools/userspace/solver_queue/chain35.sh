# fork H (coordinator GO Dec 18): per-trial stock-outcome rerun of the broad-sweep cov runs. ONE parent, lowest priority: starts after chain31 and chain33 have ended and a slot is free (<3 fnfuzz parents for 60 s).
# Each original run script is copied with sed: O=$P/out -> $P/out_st, FNFUZZ_LISTDIFFS=1 -> 2 (one AT line per agreeing trial incl. stock st), done-markers/chain markers dropped. Seeds are deterministic, so trial k of the rerun = trial k of the original covout.
# Order: GLDriver, GLEngine, (glprog: F's in-process runs, separate), GA/VA/libGL.
cd $HOME/rung3/fnf_F
while ps auxww | grep -E "[c]hain31.sh|[c]hain33.sh|[c]hain32.sh|[c]hain36.sh" > /dev/null; do sleep 60; done
low=0
while [ $low -lt 3 ]; do
  n=$(ps auxww | grep -E "[f]nfuzz" | grep -vE "sh |gdb" | grep -E "tsv" | wc -l | tr -d ' ')
  if [ "$n" -lt 3 ]; then low=$((low+1)); else low=0; fi
  sleep 20
done
P=$HOME/rung3/proof_h; mkdir -p $P/out_st $P/st
echo "chain35 start $(date +%H:%M:%S) parents=$n" >> d_solver/chain35.log
mk() { sed 's#O=\$P/out#O=$P/out_st#; s#FNFUZZ_LISTDIFFS=1#FNFUZZ_LISTDIFFS=2#g; /touch \$P\/chain[0-9]*\.done/d; s#^while \[ ! -f \$O/gld_imp_more.done \].*##' $P/$1 | sed '/^# wrong-address control/,$d' > $P/st/$1; }
run() { echo "$(date +%H:%M:%S) STAGE $1 start" >> d_solver/chain35.log; mk $1; shift_args="$2"; (cd $P; sh st/$1 $shift_args) >> d_solver/chain35_run.log 2>&1; echo "$(date +%H:%M:%S) STAGE $1 end" >> d_solver/chain35.log; }
# GLDriver
run chain6.sh
run chain7.sh
run chain8.sh
run chain_rz.sh 1
run chain_rz.sh 2
run gld_imp_more.sh
run gld_rz_alone7b.sh
touch d_solver/chain35.gld.done
# GLEngine 12-trial all-row coverage runs (cov part only)
for L in plain27 ctx30; do
  sed 's#O=\$U/proof_h/gl;#O=$U/proof_h/out_st/gl;#; s#FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1#FNFUZZ_LISTCTX=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_FLOATARGS=1#' $P/../proof_h/scale_gleng.sh | sed '/^note fnfuzz_F344b/,$d' > $P/st/scale_$L.sh
  echo "$(date +%H:%M:%S) STAGE scale_$L start" >> d_solver/chain35.log
  (cd $P; sh st/scale_$L.sh $L 12) >> d_solver/chain35_run.log 2>&1
  echo "$(date +%H:%M:%S) STAGE scale_$L end" >> d_solver/chain35.log
done
touch d_solver/chain35.gleng.done
# GA / VA (chain5 coverage 100 trials, chain9 true-extent reruns, chain10 3DCopySetup)
run chain5.sh
run chain9.sh
run chain10.sh
touch d_solver/chain35.gavalibgl.done
echo "chain35 end $(date +%H:%M:%S)" >> d_solver/chain35.log
