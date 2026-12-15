#!/bin/sh
# chain9.sh - fnfuzz_cov rerun with TRUE-extent block maps for rows whose leader set changed (fork H, Dec 15)
ulimit -u 280; PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; P=$U/proof_h; ST=/Library/ATIRadeonX1000-Rebuilt/stock; CV=$P/cov/fnfuzz_cov; O=$P/out; X=$P/ext
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG_EVERY=20
HD=$U/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed
for c in ga va; do
  case $c in ga) I=$U/us_f7ee837fall/ga/ATIRadeonX1000GA; NA=$U/fnf_F/nargs_ga.tsv;; va) I=$U/us_f7ee837fall/va/ATIRadeonX1000VADriver; NA=$U/fnf_F/nargs_va.tsv;; esac
  for k in rz ctx imp; do
    grep -qv "^\#" $X/${c}_$k.tsv || continue; n=ext_${c}_${k}_cov; E=""; [ $k = imp ] && E="FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$NA"; [ $k = ctx ] && E="FNFUZZ_LISTCTX=1"
    echo "$(date '+%b %d %H:%M:%S') pid=$$ bin=fnfuzz_cov ledger=$X/${c}_$k.tsv trials=100 out=$O/$n.out (fork H true-extent coverage rerun $c $k)" >> $U/inflight.txt
    env $E FNFUZZ_COVBLOCKS=$X/${c}_${k}_blocks.tsv FNFUZZ_COVOUT=$O/${n}_hits.txt FNFUZZ_TRIALLOG=$O/$n.trials $CV $X/${c}_$k.tsv $P/stockcopy_$c $I 100 > $O/$n.out 2> $O/$n.err; echo $? > $O/$n.rc; touch $O/$n.done
  done
done
export FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$U/fnf_F/nargs_gld.tsv
echo "$(date '+%b %d %H:%M:%S') pid=$$ bin=fnfuzz_cov ledger=$X/gld_imp.tsv trials=150 out=$O/ext_gld_imp_cov.out (fork H true-extent coverage rerun GLDriver imp)" >> $U/inflight.txt
FNFUZZ_COVBLOCKS=$X/gld_imp_blocks.tsv FNFUZZ_COVOUT=$O/ext_gld_imp_cov_hits.txt FNFUZZ_TRIALLOG=$O/ext_gld_imp_cov.trials $CV $X/gld_imp.tsv $P/stockcopy_gld $HD 150 > $O/ext_gld_imp_cov.out 2> $O/ext_gld_imp_cov.err; echo $? > $O/ext_gld_imp_cov.rc; touch $O/ext_gld_imp_cov.done
touch $P/chain9.done
