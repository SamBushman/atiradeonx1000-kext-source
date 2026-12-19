#!/bin/sh
# usage: catchcov3.sh S|R -- fork G Dec 19: allocate catch-frame row (F's catch_alloc.spec, throw from _malloc:1) with COVBLOCKS: entry 97c17424, call _S_refill 97c174e0, pad 97c17508 (head 24a4, 2560, 2588)
D=$HOME/rung3/glp354/catch; cd $D || exit 1
echo "$(date +%T) catchcov3 $1 (fork G, 20 trials <2min)" >> $HOME/rung3/inflight.txt
if [ $1 = S ]; then printf "437\t97c17424,97c174e0,97c17508\n" > blocks3_S.tsv; export FNFUZZ_COVBLOCKS=$D/blocks3_S.tsv
else printf "437\t24a4,2560,2588\n" > blocks3_R.tsv; export FNFUZZ_COVBLOCKS=$D/blocks3_R.tsv FNFUZZ_COVBLOCKS_SIDE=R; fi
rm -f cov3_$1.out; export FNFUZZ_COVOUT=$D/cov3_$1.out COVBIN=fnfuzz_stubfn_cov17 CATCH_ENV=FNFUZZ_ENDON=__Unwind_Resume
$HOME/rung3/glp354/catch3.sh cov3$1 real 20 _malloc:1 | head -3
awk '{print $4}' cov3_$1.out | sort | uniq -c | tr "\n" ";"; echo
