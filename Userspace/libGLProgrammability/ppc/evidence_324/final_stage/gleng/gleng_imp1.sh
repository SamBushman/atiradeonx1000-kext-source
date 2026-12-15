#!/bin/sh
# gleng_imp1.sh NAME TRIAL - import-call dump (IMPDUMP) of one trial, stock and rebuilt, ONERUN
ulimit -u 280; U=$HOME/rung3; O=$U/wi_g324/f7ee837fgh; cd $O
for s in S R; do FNFUZZ_ONE=$s:$2 FNFUZZ_ONERUN=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPDUMP=1 FNFUZZ_ALARM_US=3000000 $U/fnf_F/fnfuzz_F344b $O/imp3_16.tsv $U/gleng_fz/GLEngine_stockcopy $U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt 200 $1 2>&1 | grep -v "^interposer" | cut -c1-220 > imp1_$1_$2.$s.txt; done
echo "== $1 t$2"; diff imp1_$1_$2.S.txt imp1_$1_$2.R.txt | head -30
