#!/bin/sh
ulimit -u 280; export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; O=$U/gleng_rerun_11fe9981_imp3; Z=$U/gleng_fz
cd $O
FNFUZZ_PROFILE= FNFUZZ_GRAPHSPEC=$Z/gleng_graph_spec.txt FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_STACKFILL=0 FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_DATA=$O/data_addrs_same.tsv FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 $U/fnf_F/fnfuzz_F344b $O/imp3_same_dir.tsv $Z/GLEngine_stockcopy $O/stockcopy 100 > $O/imp3_same_dir.out 2> $O/imp3_same_dir.err; echo $? > $O/imp3_same_dir.rc
