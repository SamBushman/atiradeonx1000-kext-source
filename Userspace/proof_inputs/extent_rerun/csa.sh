#!/bin/sh
# csa.sh - whole-arena dump of EVERY differing trial: head (rebuilt) vs stock, and stock-copy vs stock, _radeon3DCopySetup, 1000 trials (fork H)
ulimit -u 280; export PATH=/usr/local/bin:$PATH; U=$HOME/rung3; P=$U/proof_h; ST=/Library/ATIRadeonX1000-Rebuilt/stock/ga_ATIRadeonX1000GA; FZ=$U/fnf_F/fnfuzz_F344b; I=$U/us_f7ee837fall/ga/ATIRadeonX1000GA
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_VERBOSE=1 FNFUZZ_DUMPALL=1 FNFUZZ_LISTDIFFS=1
mkdir -p $P/csa/h $P/csa/c
echo "$(date "+%b %d %H:%M:%S") pid=$$ bin=fnfuzz_F344b ledger=ga_cs.tsv whole-arena dump of every differing trial, head and copy (fork H 3DCopySetup)" >> $U/inflight.txt
FNFUZZ_DUMPARENA=$P/csa/h/a $FZ $P/ga_cs.tsv $ST $I 1000 > $P/csa/h.out 2>&1
FNFUZZ_DUMPARENA=$P/csa/c/a $FZ $P/ga_cs_same.tsv $ST $P/stockcopy_ga 1000 > $P/csa/c.out 2>&1
touch $P/csa.done
cd $P && sh ./chain9.sh
