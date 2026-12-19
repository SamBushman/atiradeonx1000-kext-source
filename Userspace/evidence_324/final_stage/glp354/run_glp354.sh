#!/bin/sh
# run_glp354.sh (fork G, Dec 18): head354 glprog differential for the 9 changed functions (allocate, checkAllocList + 7 layout-only STREAM rows that have a b7 row), F's in-process harness recipe
# (inproc2.sh / g3run.sh): per type rz|ctx|imp: real (stock vs head354 sbs image, with true-extent coverage), sc (stock vs byte copy of stock, must be 0 DIFF), rot (head offsets rotated one row, must differ). 150 trials.
ulimit -u 280; export PATH=/usr/local/bin:$PATH; U=$HOME/rung3; F=$U/fnf_F; D=$U/glp354; O=$D/out; mkdir -p $O
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$U/us_b27c03f7/sbs/libGLProgrammability.dylib; SC=$F/d_ctl/stock_copy.dylib; B=$U/g181_g1/fnfuzz_stubfn_cov10; T=${TRIALS:-150}
md5 -q $B > $O/binary_md5.txt; md5 -q $GB > $O/image_md5.txt; md5 -q $ST > $O/stock_md5.txt; md5 -q $SC > $O/stockcopy_md5.txt
$U/gld59/image_identity $ST $GB _AddAtom > $O/identity.txt 2>&1 || { echo INVALID > $O/INVALID; exit 3; }
cd $F
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000
for t in ${TYPES:-rz ctx imp}; do
  unset FNFUZZ_NANMODE FNFUZZ_INTERPOSE FNFUZZ_IMPORT_NARGS
  [ $t = imp ] && export FNFUZZ_NANMODE=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$F/nargs_glprog.tsv
  for m in real sc rot; do
    case $m in sc) IM=$SC;; *) IM=$GB;; esac
    C=""; [ $m = real ] && C="FNFUZZ_COVBLOCKS=$D/${t}_blocks.tsv FNFUZZ_COVOUT=$O/${t}_real.covout"
    rm -f $O/${t}_$m.covout
    echo "$(date +%b\ %e\ %T) pid=$$ run_glp354 $t $m trials=$T (fork G)" >> $U/inflight.txt
    env $C FNFUZZ_TRIALLOG=$O/${t}_$m.trials FNFUZZ_TRIALLOG_EVERY=20 $B $D/${t}_$m.tsv $ST $IM $T > $O/${t}_$m.out 2> $O/${t}_$m.err; echo $? > $O/${t}_$m.rc
  done
done
touch $O/all.done
