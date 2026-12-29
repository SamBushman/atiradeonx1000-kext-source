#!/bin/sh
# DESIGN ONLY (G, Dec 28) - not run. Modeled on solver_run_mut_h5.sh (real/sc/rot) but the ledger carries helper rows for FNFUZZ_PRECALL.
# usage: sh run_pools.sh ROW(_ShFinalize|FreeGlobalPools) TRIALS MODE(real|sc|rot) [ROTNAME]
ulimit -u 280
cd $HOME/rung3/fnf_F || exit 1
N=$1; TR=${2:-100}; M=${3:-real}
BIN=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov17         # md5 c6c4a6f9c687102ae0343ac3ede88107 (has FNFUZZ_PRECALL at source line 1138 and the cov env)
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_f7e3be71/sbs/libGLProgrammability.dylib; SC=$PWD/d_ctl/stock_copy.dylib
[ "$(md5 -q $GB)" = 17b6fbb0583d1ae108e00a0e9f4421c4 ] || { echo wrong-image; exit 1; }
L=$HOME/rung3/fnf_F/d_pools/ledger_pools.tsv      # copy of ledger_pools.tsv (md5 1ca1aabf...)
O=d_pools/out; mkdir -p $O
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=5000000 FNFUZZ_ARENA_KB=512
# imp type: interposer records the import calls (delete, lock, ...): without it FreeGlobalPools/_ShFinalize change only the heap and the digest is empty (all trials identical, uninformative)
export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv
case $N in _ShFinalize) export FNFUZZ_PRECALL=_ShInitialize;; FreeGlobalPools) export FNFUZZ_PRECALL=InitializeGlobalPools;; *) echo bad row; exit 2;; esac
export FNFUZZ_COVBLOCKS=$PWD/d_pools/blocks_pools_stock.tsv FNFUZZ_COVOUT=$PWD/$O/$N.$M.cov
if [ $M = sc ]; then : > $O/$N.$M.tsv; else grep '^#' $L > $O/$N.$M.tsv; fi   # sc: the awk below rewrites the #anchor line too
case $M in
 real) cat $L | grep -v '^#' >> $O/$N.$M.tsv; img=$GB;;
 sc)   awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3;print;next} /^#/{print;next}{$4=$3;print}' $L >> $O/$N.$M.tsv; img=$SC;;     # head column AND the #anchor line's head column := stock address (the copy lives at stock offsets; the anchor line fixes g_areb: a PRECALL/row call is g_ap[1]+(col4 - g_areb))
 rot)  # target row gets the head address of the next row (cyclic): FreeGlobalPools -> InitializeGlobalPools (returns at once with the global set: no calls -> DT), _ShFinalize -> _ShInitialize (global set: other call trace -> DT)
       awk -F'\t' -v n=$N 'BEGIN{OFS="\t"} /^#/{next} {k++; r[k]=$0; nme[k]=$2; ad[k]=$4} END{for(i=1;i<=k;i++){j=(i%k)+1; m=split(r[i],a,"\t"); if(nme[i]==n) a[4]=ad[j]; s=a[1]; for(c=2;c<=m;c++) s=s"\t"a[c]; print s}}' $L >> $O/$N.$M.tsv; img=$GB;;
esac
$BIN $O/$N.$M.tsv $ST $img $TR $N > $O/$N.$M.out 2> $O/$N.$M.err    # 5th arg = row filter: helper rows are loaded but only $N is run
grep -a "^AT\|^DT" $O/$N.$M.out | sed 's/.*stock st=\([0-9]*\) r3=\([0-9a-f]*\).*rebuilt st=\([0-9]*\) r3=\([0-9a-f]*\).*/\1 \3/' | sort | uniq -c | tr '\n' ';'; echo
