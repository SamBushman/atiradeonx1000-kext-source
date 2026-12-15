#!/bin/sh
# audit.sh - second-seed re-run (FNFUZZ_SEEDOFF=1000, 24 trials) of copy control + rotated control + coverage for 20 random GLEngine VERIFIED rows (fork H, Dec 15)
ulimit -u 280; export PATH=/usr/local/bin:$PATH; U=$HOME/rung3; P=$U/proof_h; A=$P/audit; C=$P/cov; S=$U/gleng_fz/GLEngine_stockcopy; I=$U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt
ENV="FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_SEEDOFF=1000"
echo "$(date '+%b %d %H:%M:%S') pid=$$ bin=fnfuzz_cov3 ledger=$A/a_real.tsv trials=24 out=$A/real.out (fork H audit of 20 VERIFIED rows, second seed set)" >> $U/inflight.txt
env $ENV FNFUZZ_COVBLOCKS=$A/a_blocks.tsv FNFUZZ_COVOUT=$A/real_covout.txt $C/fnfuzz_cov3 $A/a_real.tsv $S $I 24 > $A/real.out 2> $A/real.err
env $ENV $C/fnfuzz_cov3 $A/a_same.tsv $S $P/gl/stockcopy 24 > $A/same.out 2> $A/same.err
env $ENV $C/fnfuzz_cov3 $A/a_rot.tsv $S $I 24 > $A/rot.out 2> $A/rot.err
touch $A/audit.done
