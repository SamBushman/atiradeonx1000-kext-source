#!/bin/sh
# fork H: libGL _CGLSetCurrentContext/_CGLGetCurrentContext retyped v->i (ret_need), head+same+rot, 100 trials
ulimit -u 280; PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; P=$U/proof_h/cgl; ST=/Library/ATIRadeonX1000-Rebuilt/stock; FZ=$U/fnf_F/fnfuzz_F344b
S=$ST/libGL.dylib; I=$U/us_f7ee837fall/sbs/libGL.dylib; SC=$U/proof_h/stockcopy_libgl; L=$P/libgl_cgl.tsv; t=100
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG_EVERY=20 FNFUZZ_INTERPOSE=1
awk -F"\t" "BEGIN{OFS=\"\t\"} /^#anchor/{\$4=\$3; print; next} /^#/{print;next} {\$4=\$3; print}" $L > $P/same.tsv
python3 - $L $P/rot.tsv <<"PY"
import sys
anc=[l for l in open(sys.argv[1]) if l.startswith("#anchor")]
rows=[l.rstrip("\n").split("\t") for l in open(sys.argv[1]) if not l.startswith("#")]
ad=[r[3] for r in rows]
with open(sys.argv[2],"w") as f:
    f.writelines(anc)
    for i,r in enumerate(rows):
        r[3]=ad[(i+1)%len(rows)]; f.write("\t".join(r)+"\n")
PY
for n in same rot head; do
 case $n in same) led=$P/same.tsv; img=$SC;; rot) led=$P/rot.tsv; img=$I;; head) led=$L; img=$I;; esac
 echo "$(date "+%b %e %H:%M:%S") pid=$$ bin=fnfuzz_F344b ledger=$led trials=$t out=$P/$n.out (fork H j175 libgl cgl $n)" >> $U/inflight.txt
 FNFUZZ_TRIALLOG=$P/$n.trials $FZ $led $S $img $t > $P/$n.out 2> $P/$n.err; echo $? > $P/$n.rc
done
echo "$(date "+%b %e %H:%M:%S") pid=$$ bin=fnfuzz_cov ledger=$L trials=$t out=$P/cov.out (fork H j175 cov)" >> $U/inflight.txt
FNFUZZ_COVBLOCKS=$P/blocks.tsv FNFUZZ_COVOUT=$P/cov_hits.txt FNFUZZ_TRIALLOG=$P/cov.trials $U/proof_h/cov/fnfuzz_cov $L $SC $I $t > $P/cov.out 2> $P/cov.err; echo $? > $P/cov.rc
touch $P/DONE
