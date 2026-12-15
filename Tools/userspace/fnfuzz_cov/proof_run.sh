#!/bin/sh
# proof_run.sh CORPUS(ga|va|libgl) KIND(rz|ctx|imp) TRIALS - head-image differential + the two mandatory controls for one ledger (fork H, proof-ledger)
# head = f7ee837f image; ctl_same: rebuilt column = stock column, image = byte copy of stock; ctl_rot: rebuilt addresses rotated by one row, image = head.
ulimit -u 280; PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; P=$U/proof_h; ST=/Library/ATIRadeonX1000-Rebuilt/stock; FZ=$U/fnf_F/fnfuzz_F344b
c=$1; k=$2; t=$3
case $c in
 ga) S=$ST/ga_ATIRadeonX1000GA; I=$U/us_f7ee837fall/ga/ATIRadeonX1000GA; NA=$U/fnf_F/nargs_ga.tsv;;
 va) S=$ST/va_ATIRadeonX1000VADriver; I=$U/us_f7ee837fall/va/ATIRadeonX1000VADriver; NA=$U/fnf_F/nargs_va.tsv;;
 libgl) S=$ST/libGL.dylib; I=$U/us_f7ee837fall/sbs/libGL.dylib; NA=$U/fnf_F/nargs_libgl.tsv;;
esac
L=$P/${c}_$k.tsv; O=$P/out; mkdir -p $O; SC=$P/stockcopy_$c; [ -f $SC ] || cp $S $SC
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG_EVERY=20
[ $k = imp ] && export FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$NA
[ $k = ctx ] && export FNFUZZ_LISTCTX=1
awk -F'\t' 'BEGIN{OFS="\t"} /^#anchor/{$4=$3; print; next} /^#/{print;next} {$4=$3; print}' $L > $P/${c}_${k}_same.tsv
python3 - $L $P/${c}_${k}_rot.tsv <<'PY'
import sys
anc=[l for l in open(sys.argv[1]) if l.startswith('#anchor')]
rows=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if not l.startswith('#')]
ad=[r[3] for r in rows]
with open(sys.argv[2],'w') as f:
    f.writelines(anc)
    for i,r in enumerate(rows):
        r[3]=ad[(i+1)%len(rows)]; f.write('\t'.join(r)+'\n')
PY
run() { n=$1; led=$2; img=$3
  echo "$(date '+%b %d %H:%M:%S') pid=$$ bin=fnfuzz_F344b ledger=$led trials=$t out=$O/$n.out err=$O/$n.err (fork H proof ledger $n)" >> $U/inflight.txt
  FNFUZZ_TRIALLOG=$O/$n.trials $FZ $led $S $img $t > $O/$n.out 2> $O/$n.err; echo $? > $O/$n.rc; touch $O/$n.done; }
run ${c}_${k}_same $P/${c}_${k}_same.tsv $SC
run ${c}_${k}_rot  $P/${c}_${k}_rot.tsv  $I
run ${c}_${k}_head $L $I
