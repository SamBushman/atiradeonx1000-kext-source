#!/bin/sh
ulimit -u 280; export PATH=/usr/local/bin:$PATH; cd ~/rung3/proof_h/cov; rm -f gl_covout.txt
echo "$(date "+%b %d %H:%M:%S") pid=$$ bin=fnfuzz_cov ledger=gl_plain27.tsv rows=@0,199 trials=12 out=gl_cov.out (fork H block coverage, GLEngine head)" >> ~/rung3/inflight.txt
FNFUZZ_COVBLOCKS=$PWD/gl_blocks.tsv FNFUZZ_COVOUT=$PWD/gl_covout.txt FNFUZZ_LISTCTX=1 FNFUZZ_LISTUNINF=1 FNFUZZ_FLOATARGS=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG=$PWD/gl_cov.trials FNFUZZ_TRIALLOG_EVERY=20 ./fnfuzz_cov gl_plain27.tsv ~/rung3/gleng_fz/GLEngine_stockcopy ~/rung3/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt 12 @0,199 > gl_cov.out 2> gl_cov.err; echo $? > gl_cov.rc; touch gl_cov.done
