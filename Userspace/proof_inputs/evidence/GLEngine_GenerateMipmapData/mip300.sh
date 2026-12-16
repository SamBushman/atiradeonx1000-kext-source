#!/bin/sh
# mip300.sh IDX - fork H, Dec 15: _gleGenerateMipmapData at 300 trials on head, same ledger POSITION (seeds) as the c2 shard run: fnfuzz_cov (true-extent coverage), stock-copy control, rotated control
ulimit -u 280; export PATH=/usr/local/bin:$PATH; U=$HOME/rung3; P=$U/proof_h; G=$P/gl60x; O=$P/mip300; mkdir -p $O; X=@$1,1
S=$U/gleng_fz/GLEngine_stockcopy; I=$U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt
export FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_TRIALLOG_EVERY=20 FNFUZZ_LISTDIFFS=2
echo "$(date '+%b %d %H:%M:%S') pid=$$ mip300 idx=$1 300 trials (fork H)" >> $U/inflight.txt
FNFUZZ_COVBLOCKS=$G/ctx30_blocks.tsv FNFUZZ_COVOUT=$O/cov_hits.txt FNFUZZ_TRIALLOG=$O/cov.trials $P/cov/fnfuzz_cov $G/c2.tsv $S $I 300 $X > $O/cov.out 2> $O/cov.err; echo $? > $O/cov.rc
FNFUZZ_TRIALLOG=$O/same.trials $U/fnf_F/fnfuzz_F344b $G/c2_same.tsv $S $P/gl/stockcopy 300 $X > $O/same.out 2> $O/same.err; echo $? > $O/same.rc
FNFUZZ_TRIALLOG=$O/rot.trials $U/fnf_F/fnfuzz_F344b $G/c2_rot.tsv $S $I 300 $X > $O/rot.out 2> $O/rot.err; echo $? > $O/rot.rc
touch $O/done
