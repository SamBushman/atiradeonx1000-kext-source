#!/bin/sh
ulimit -u 280; export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; O=$U/gleng_rerun_11fe9981_imp3/resid; mkdir -p $O; Z=$U/gleng_fz; D=$U/gleng_rerun_ledgers_11fe9981; I=$U/gleng_11fe9981/gleng_link/GLEngine_rebuilt
cd $O
for F in 0 01010101 ffffffff a5a5a5a5; do
 FNFUZZ_STACKFILL=$F FNFUZZ_GRAPHSPEC=$Z/gleng_graph_spec.txt FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_DATA=$D/data_addrs_11fe9981.tsv FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_LISTDIFFS=1 $U/fnf_F/fnfuzz_F344b $U/gleng_rerun_11fe9981_imp3/imp3_head_2.tsv $Z/GLEngine_stockcopy $I 100 > fill_$F.out 2> fill_$F.err
done
FNFUZZ_STACKFILL=0 FNFUZZ_VERBOSE=1 FNFUZZ_DUMPARENA=1 FNFUZZ_DUMPALL=1 FNFUZZ_GRAPHSPEC=$Z/gleng_graph_spec.txt FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_DATA=$D/data_addrs_11fe9981.tsv FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=3000000 $U/fnf_F/fnfuzz_F344b $U/gleng_rerun_11fe9981_imp3/imp3_head_2.tsv $Z/GLEngine_stockcopy $I 100 > dump.out 2> dump.err
touch done
