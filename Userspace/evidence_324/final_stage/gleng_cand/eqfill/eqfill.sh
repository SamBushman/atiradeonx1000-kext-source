#!/bin/sh
ulimit -u 280; PATH=/usr/local/bin:$PATH
U=$HOME/rung3; Z=$U/gleng_fz; P=$U/proof_h; O=$U/gleng_cand/eqfill; mkdir -p $O
I=$U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt; ST=$Z/GLEngine_stockcopy; CP=$Z/GLEngine_stockcopy2
cd $Z
export FNFUZZ_GRAPHSPEC=$Z/gleng_graph_spec.txt FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_STACKFILL=5a5a5a5a FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000
for spec in "27 default" "100 default" "100 graph"; do
  set -- $spec; r=$1; pr=$2
  if [ $pr = graph ]; then export FNFUZZ_PROFILE=graph; else unset FNFUZZ_PROFILE; fi
  FNFUZZ_DATA=$Z/data_addrs_f7ee837fgh.tsv nice ./fnfuzz_gs85 $P/imp3/imp3_head.tsv $ST $I 150 @$((r-1)),1 > $O/r${r}_${pr}_real.out 2>&1
  FNFUZZ_DATA=$P/imp3/data_addrs_stockcopy.tsv nice ./fnfuzz_gs85 $P/imp3/imp3_same.tsv $ST $CP 150 @$((r-1)),1 > $O/r${r}_${pr}_ctl.out 2>&1
  FNFUZZ_DATA=$Z/data_addrs_f7ee837fgh.tsv nice ./fnfuzz_gs85 $P/imp3/imp3_rot.tsv $ST $I 150 @$((r-1)),1 > $O/r${r}_${pr}_rot.out 2>&1
done
# ImagingPackData, ctx30 harness (fnfuzz_cov), same fill
U2=$U/gleng_cand/final1
export FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_COVBLOCKS=$U/proof_h/cov/gl_blocks_ctx30.tsv FNFUZZ_COVOUT=/dev/null
unset FNFUZZ_PROFILE FNFUZZ_GRAPHSPEC FNFUZZ_IMPORT_NARGS FNFUZZ_INTERPOSE FNFUZZ_STACKREC FNFUZZ_ADDRDEP FNFUZZ_DATA
nice $U/proof_h/cov/fnfuzz_cov $U2/ctx30.tsv $ST $U/gleng_final1/gleng_link/GLEngine_rebuilt 150 @464,1 > $O/pack_real.out 2>&1
nice $U/proof_h/cov/fnfuzz_cov $U2/ctx30.tsv $ST $Z/GLEngine_stockcopZ 150 @464,1 > $O/pack_ctl.out 2>&1
md5 $ST $CP $I >> $O/md5.txt
touch $O/done
