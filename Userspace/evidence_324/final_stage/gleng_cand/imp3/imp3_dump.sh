#!/bin/sh
ulimit -u 280; PATH=/usr/local/bin:$PATH
U=$HOME/rung3; Z=$U/gleng_fz; P=$U/proof_h; O=$U/gleng_cand/imp3/impdump; mkdir -p $O
I=$U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt; ST=$Z/GLEngine_stockcopy
cd $Z
export FNFUZZ_GRAPHSPEC=$Z/gleng_graph_spec.txt FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_STACKFILL=0 FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_DATA=$Z/data_addrs_f7ee837fgh.tsv FNFUZZ_IMPDUMP=1
for spec in "100 default 9" "100 graph 3" "27 default 54"; do
  set -- $spec; r=$1; pr=$2; n=$3
  if [ $pr = graph ]; then export FNFUZZ_PROFILE=graph; else unset FNFUZZ_PROFILE; fi
  ./fnfuzz_gs85 $P/imp3/imp3_head.tsv $ST $I $n @$((r-1)),1 > $O/r${r}_${pr}.out 2> $O/r${r}_${pr}.err
done
touch $O/done
