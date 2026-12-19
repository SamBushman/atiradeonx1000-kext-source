#!/bin/sh
# usage: catchcov.sh S|R -- fork G Dec 19: _M_destroy catch-frame row (20 trials) with FNFUZZ_COVBLOCKS/COVOUT on the stock (S) or head (R) side
D=$HOME/rung3/glp354/catch; cd $D || exit 1
echo "$(date +%T) catchcov $1 (fork G, 20 trials <2min)" >> $HOME/rung3/inflight.txt
if [ $1 = S ]; then printf "437\t97c165cc,97c1660c,97c16610,97c16614,97c16638,97c1664c,97c16650,97c16658,97c1665c,97c16660\n" > blocks_S.tsv; export FNFUZZ_COVBLOCKS=$D/blocks_S.tsv
else printf "437\t1eec,1f2c,1f30,1f34,1f58,1f6c,1f70,1f78,1f7c,1f80\n" > blocks_R.tsv; export FNFUZZ_COVBLOCKS=$D/blocks_R.tsv FNFUZZ_COVBLOCKS_SIDE=R; fi
rm -f cov_$1.out; export FNFUZZ_COVOUT=$D/cov_$1.out FNFUZZ_ENDON=___cxa_call_unexpected
$HOME/rung3/glp354/catch1.sh cov$1 real 20 | head -4
sort -k4 cov_$1.out | awk '{print $4}' | sort | uniq -c | tr "\n" ";"; echo
