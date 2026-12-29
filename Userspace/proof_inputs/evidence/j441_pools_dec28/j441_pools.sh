export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
ulimit -u 280
cd $HOME/rung3/fnf_F || exit 1; U=$HOME/rung3
BIN=$U/g181_g1/fnfuzz_stubfn_cov17
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$U/us_f7e3be71/sbs/libGLProgrammability.dylib; SC=$PWD/d_ctl/stock_copy.dylib
[ "$(md5 -q $BIN)" = c6c4a6f9c687102ae0343ac3ede88107 ] || { echo wrong-bin; exit 1; }
[ "$(md5 -q $GB)" = 17b6fbb0583d1ae108e00a0e9f4421c4 ] || { echo wrong-image; exit 1; }
[ "$(md5 -q $PWD/d_pools/ledger_pools.tsv)" = 1ca1aabfcf2667c658725a17a3005941 ] || { echo wrong-ledger; exit 1; }
echo "$(date "+%b %d %H:%M:%S") pid=$$ j441 H: libGLProgrammability _ShFinalize (PRECALL _ShInitialize) and FreeGlobalPools (PRECALL InitializeGlobalPools), G ledger_pools 1ca1aabf (retyped i per exact2 by retchk), blocks cc623086, bin fnfuzz_stubfn_cov17 c6c4a6f9, interposer imp env; modes real/sc/rot, 100 trials, A/B repeat in equal-length dirs outA/outB (D43)" >> $U/inflight.txt
L0=$PWD/d_pools/ledger_pools.tsv; L=$PWD/d_pools/ledger_pools_typed.tsv
RETNEED=$U/fnf_F/ret_need_exact2.tsv python3 $U/fnf_F/retchk.py $L0 libGLProgrammability --fix $L > $PWD/d_pools/retchk.out 2>&1; tail -2 $PWD/d_pools/retchk.out >> $U/inflight.txt
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=5000000 FNFUZZ_ARENA_KB=512
export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv
for R in A B; do
 O=d_pools/out$R; mkdir -p $O
 for N in _ShFinalize FreeGlobalPools; do
  case $N in _ShFinalize) export FNFUZZ_PRECALL=_ShInitialize;; FreeGlobalPools) export FNFUZZ_PRECALL=InitializeGlobalPools;; esac
  for M in real sc rot; do
   export FNFUZZ_COVBLOCKS=$PWD/d_pools/blocks_pools_stock.tsv FNFUZZ_COVOUT=$PWD/$O/$N.$M.cov
   grep '^#' $L > $O/$N.$M.tsv
   case $M in
    real) grep -v '^#' $L >> $O/$N.$M.tsv; img=$GB;;
    sc) (grep -v '^#' $L | awk 'BEGIN{OFS="\t"}{$4=$3;print}') >> $O/$N.$M.tsv; img=$SC;;
    rot) awk -F'\t' -v n=$N 'BEGIN{OFS="\t"} /^#/{next} {k++; r[k]=$0; nme[k]=$2; ad[k]=$4} END{for(i=1;i<=k;i++){j=(i%k)+1; m=split(r[i],a,"\t"); if(nme[i]==n) a[4]=ad[j]; s=a[1]; for(c=2;c<=m;c++) s=s"\t"a[c]; print s}}' $L >> $O/$N.$M.tsv; img=$GB;;
   esac
   $BIN $O/$N.$M.tsv $ST $img 100 $N > $O/$N.$M.out 2> $O/$N.$M.err; echo $? > $O/$N.$M.rc
  done
 done
 touch $O/DONE
done
echo "$(date "+%b %d %H:%M:%S") j441 done" >> $U/inflight.txt
