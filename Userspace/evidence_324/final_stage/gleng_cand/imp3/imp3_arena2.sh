#!/bin/sh
ulimit -u 280; PATH=/usr/local/bin:$PATH
U=$HOME/rung3; Z=$U/gleng_fz; P=$U/proof_h; O=$U/gleng_cand/imp3/arena2; mkdir -p $O
I=$U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt; ST=$Z/GLEngine_stockcopy; CP=$Z/GLEngine_stockcopy2
cd $Z
export FNFUZZ_GRAPHSPEC=$Z/gleng_graph_spec.txt FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_STACKFILL=0 FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_VERBOSE=1 FNFUZZ_LISTDIFFS=1
for spec in "27 default" "100 default" "100 graph"; do
  set -- $spec; r=$1; pr=$2
  if [ $pr = graph ]; then export FNFUZZ_PROFILE=graph; else unset FNFUZZ_PROFILE; fi
  FNFUZZ_DATA=$Z/data_addrs_f7ee837fgh.tsv FNFUZZ_DUMPARENA=$O/r${r}_${pr}_real ./fnfuzz_gs85 $P/imp3/imp3_head.tsv $ST $I 200 @$((r-1)),1 > $O/r${r}_${pr}_real.out 2>&1
  FNFUZZ_DATA=$P/imp3/data_addrs_stockcopy.tsv FNFUZZ_DUMPARENA=$O/r${r}_${pr}_ctl ./fnfuzz_gs85 $P/imp3/imp3_same.tsv $ST $CP 200 @$((r-1)),1 > $O/r${r}_${pr}_ctl.out 2>&1
done
md5 $ST $CP $I > $O/md5.txt
touch $O/done
