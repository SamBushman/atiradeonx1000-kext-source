#!/bin/sh
# arena diff of the first differing trial of one row, graph profile
ulimit -u 280; U=$HOME/rung3; Z=$U/gleng_fz; O=$U/wi_g324/f7ee837fgh; cd $Z; export PATH=/usr/local/bin:$PATH
NAME=$1
env FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=$Z/gleng_graph_spec.txt FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_STACKFILL=0 FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_DATA=$Z/data_addrs_f7ee837fgh.tsv FNFUZZ_ALARM_US=3000000 FNFUZZ_VERBOSE=1 FNFUZZ_DUMPARENA=$O/ar_$NAME $U/fnf_F/fnfuzz_F344b $O/imp3.tsv $Z/GLEngine_stockcopy $U/gleng_f7ee837fgh/gleng_link/GLEngine_rebuilt 200 $NAME > $O/ar_$NAME.out 2> $O/ar_$NAME.err
cmp -l $O/ar_$NAME.S $O/ar_$NAME.R | wc -l
cmp -l $O/ar_$NAME.S $O/ar_$NAME.R | head -24 | awk '{printf "%x S=%s R=%s\n", $1-1, $2, $3}'
