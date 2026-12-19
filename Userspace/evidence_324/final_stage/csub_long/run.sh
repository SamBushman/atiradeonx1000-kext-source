#!/bin/sh
# fork G: _gleColorSubTable trial 52, both sides one at a time, alarm 60 s, stack fill none (as in the sweep), same env as the classify row run
ulimit -u 280; export PATH=/usr/local/bin:$PATH; U=$HOME/rung3; O=$U/gleng_classify_11fe9981; Z=$U/gleng_fz; S=$Z/GLEngine_stockcopy; I=$U/gleng_11fe9981/gleng_link/GLEngine_rebuilt; B=$U/fnf_F/fnfuzz_F344b; C=$O/csub_long
export FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=60000000
echo "$(date +%T) pid=$$ csub_long start" >> $U/inflight.txt
for SD in S R; do for k in 1 2; do
  s=$(date +%s); FNFUZZ_ONE=$SD:52 env FNFUZZ_ONERUN=1 FNFUZZ_ONERUN_$SD=1 $B $O/row.gleColorSubTable.tsv $S $I 100 > $C/$SD.$k.out 2> $C/$SD.$k.err; echo $? > $C/$SD.$k.rc; e=$(date +%s); echo "$SD run$k seconds $((e-s)) rc $(cat $C/$SD.$k.rc)" >> $C/times.txt
done; done
touch $C/done
