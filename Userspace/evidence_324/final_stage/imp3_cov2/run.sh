#!/bin/sh
# fork G: imp3 coverage run for the two rows H needs (5 _gleOptimizeDisplayListCreateHashTable, 8 _gliDestroyRendererInfo). head/same/rot with the cov binary (FNFUZZ_COVBLOCKS+COVOUT, LISTDIFFS=2), plus the F344b head run with the same env (LISTDIFFS=2) to compare per-trial AT lines.
ulimit -u 280; export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; O=$U/gleng_imp3_cov2; Z=$U/gleng_fz; L=$U/gleng_rerun_ledgers_11fe9981; S=$Z/GLEngine_stockcopy; I=$U/gleng_11fe9981/gleng_link/GLEngine_rebuilt; C=$U/proof_h/cov/fnfuzz_cov; F=$U/fnf_F/fnfuzz_F344b
cd $O; md5 -q $C > cov_md5.txt; md5 -q $F > f344b_md5.txt; cp $Z/GLEngine_stockcopy stockcopy 2>/dev/null
COMMON="FNFUZZ_PROFILE= FNFUZZ_GRAPHSPEC=$Z/gleng_graph_spec.txt FNFUZZ_IMPORT_NARGS=$Z/gleng_import_nargs2.tsv FNFUZZ_INTERPOSE=1 FNFUZZ_STACKFILL=0 FNFUZZ_STACKREC=glgProcessPixels:1:13 FNFUZZ_ADDRDEP=_gleOptimizeDisplayListCreateHashTable FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000"
echo "$(date +%T) pid=$$ imp3 cov2 start (fork G, rows 5 and 8)" >> $U/inflight.txt
env $COMMON FNFUZZ_DATA=$L/data_addrs_11fe9981.tsv FNFUZZ_COVBLOCKS=$O/blocks.tsv FNFUZZ_COVOUT=$O/head.covout $C $O/real.tsv $S $I 100 > head.out 2> head.err; echo $? > head.rc
env $COMMON FNFUZZ_DATA=$L/data_addrs_11fe9981.tsv $F $O/real.tsv $S $I 100 > head_f344b.out 2> head_f344b.err; echo $? > head_f344b.rc
env $COMMON FNFUZZ_DATA=$U/gleng_rerun_11fe9981_imp3/data_addrs_same.tsv $C $O/same.tsv $S $O/stockcopy 100 > same.out 2> same.err; echo $? > same.rc
env $COMMON FNFUZZ_DATA=$L/data_addrs_11fe9981.tsv $C $O/rot.tsv $S $I 100 > rot.out 2> rot.err; echo $? > rot.rc
touch $O/done
