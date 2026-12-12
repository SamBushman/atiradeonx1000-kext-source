cd $HOME/rung3/fnf_237
O=$HOME/rung3/fnf_E/ic
export PATH=/usr/local/bin:$PATH
S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib
N=$HOME/rung3/us_k325/sbs/libGLProgrammability.dylib
export FNFUZZ_BREADCRUMB=127.0.0.1:19778 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_ARENA_KB=512 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1
for n in ctx plain rz; do
  sed "s/19777/19778/; s/bc_R/x/" $O/udp.py > $O/udp2.py
  python3 $O/udp2.py $O/wild_bc_$n.txt < /dev/null > /dev/null 2>&1 &
  UP=$!
  sleep 1
  $O/fnfuzz_E4 $HOME/rung3/g181/led_$n.k325.tsv $S $N 12 < /dev/null > $O/wild_$n.out 2>&1
  sleep 2; kill $UP
  echo done > $O/wild_$n.done
done
