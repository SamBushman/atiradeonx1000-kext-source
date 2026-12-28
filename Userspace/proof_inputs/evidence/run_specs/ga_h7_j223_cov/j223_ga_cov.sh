export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
ulimit -u 280
cd $HOME/rung3/fnf_F || exit 1; U=$HOME/rung3; D=$U/fnf_F/h7; O=$D/ga_cov; mkdir -p $O
IMG=$U/us_f7ee837fall/ga/ATIRadeonX1000GA; ST=/Library/ATIRadeonX1000-Rebuilt/stock/ga_ATIRadeonX1000GA
[ "$(md5 -q $IMG | cut -c1-8)" = 82bb0231 ] || { echo wrong-image; exit 1; }
echo "$(date "+%b %d %H:%M:%S") pid=$$ j223 GA __AddRef coverage leg (fnfuzz_cov, true-extent blocks), ledger of j204 (__AddRef + __Probe partner), 200 trials SEEDOFF 7050, head + same + rot (coordinator Dec 27) (fork H)" >> $U/inflight.txt
export IMG FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_SEEDOFF=7050
cp $D/s40_ga2/ga.tsv $O/led.tsv; cp $D/ga_cov_blocks.tsv $O/blocks.tsv; cp $D/s40_ga2/ga.same.tsv $O/same.tsv; cp $D/s40_ga2/ga.rot.tsv $O/rot.tsv; cp $ST $O/stockcopy
FNFUZZ_COVBLOCKS=$O/blocks.tsv FNFUZZ_COVOUT=$O/covout.txt $U/proof_h/cov/fnfuzz_cov $O/led.tsv $ST $IMG 200 > $O/head.out 2> $O/head.err; echo $? > $O/head.rc
$U/fnf_F/fnfuzz_F344b $O/same.tsv $ST $O/stockcopy 200 > $O/same.out 2> $O/same.err; echo $? > $O/same.rc
$U/fnf_F/fnfuzz_F344b $O/rot.tsv $ST $IMG 200 > $O/rot.out 2> $O/rot.err; echo $? > $O/rot.rc
echo "$(date "+%b %d %H:%M:%S") j223 done" >> $U/inflight.txt
touch $O/DONE
