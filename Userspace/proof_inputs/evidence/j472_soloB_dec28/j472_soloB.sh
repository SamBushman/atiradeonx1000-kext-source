export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
ulimit -u 280
U=$HOME/rung3; F=$U/fnf_F; O=$F/h7/glpctl_run; mkdir -p $O
B17=$U/g181_g1/fnfuzz_stubfn_cov17; B18=$U/g181_g1/fnfuzz_stubfn_cov18
C=$F/h7/glpctl; SP=$C/stock_ctl.dylib; HP=$C/head_ctl.dylib
[ "$(md5 -q $B17)" = c6c4a6f9c687102ae0343ac3ede88107 ] || { echo wrong-cov17 > $O/INVALID; exit 1; }
[ "$(md5 -q $B18)" = d159df0b96d077d6fbf9eed03e006532 ] || { echo wrong-cov18 > $O/INVALID; exit 1; }
[ "$(md5 -q $SP)" = fc678607f18427f5b3410eda43eb8fac ] || { echo wrong-stock-ctl > $O/INVALID; exit 1; }
[ "$(md5 -q $HP)" = dcd5716978bf207355c05158872b8d6f ] || { echo wrong-head-ctl > $O/INVALID; exit 1; }
cp $C/ledger_glp_ctl_comb.tsv $O/ctl_comb.tsv; cp $C/ledger_glp_ctl_stock.tsv $O/ctl_stock.tsv
[ "$(md5 -q $O/ctl_comb.tsv)" = 6c3bb19b92e028c14e3d08d1b9cb80d1 ] || { echo wrong-comb > $O/INVALID; exit 1; }
[ "$(md5 -q $O/ctl_stock.tsv)" = 62705e0d3f805a222c8c34d7485aa1ac ] || { echo wrong-ctl-stock > $O/INVALID; exit 1; }
echo "$(date "+%b %d %H:%M:%S") pid=$$ j468 H: SOLO discrimination control B (coordinator ruling Dec 28 option C): glprog patched control __ZNSs5beginEv (stock_ctl fc678607, head_ctl dcd57169; ledgers comb/stock; G make_glp_ctl.py 2140b4a0), C2'/C3'/C4', cov17 c6c4a6f9 vs cov18 d159df0b, 60 trials, no capture" >> $U/inflight.txt
BASE="FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000"
run() { T=$1; BIN=$2; LED=$3; A=$4; B=$5; shift 5; env $BASE "$@" sh -c "$BIN $LED $A $B 60 > $O/$T.out 2> $O/$T.err; echo \$? > $O/$T.rc"; }
# C2' reference: cov17 old path with the second fill, flag lines expected
run c2r_17 $B17 $O/ctl_comb.tsv $SP $HP FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a
# C2': cov18 whole-range SOLO with the same word must give the same flag lines
run c2_18 $B18 $O/ctl_comb.tsv $SP $HP FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_STACKFILL_SOLO=0-8191:5a5a5a5a FNFUZZ_STACKFILL_SOLO_INFO=1
# C3': null control, SOLO word == base word 0 (cov17 with STACKFILL2=0 as reference): 0 flag lines
run c3_18 $B18 $O/ctl_comb.tsv $SP $HP FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_STACKFILL_SOLO=0-100:0
run c3r_17 $B17 $O/ctl_comb.tsv $SP $HP FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=0
# C4': stock-copy vs stock-copy (patched p vs p): SOLO whole range vs old path, equal flag counts
run c4_18 $B18 $O/ctl_stock.tsv $SP $SP FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_STACKFILL_SOLO=0-8191:5a5a5a5a
run c4_17 $B17 $O/ctl_stock.tsv $SP $SP FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a
# repeat of the cov17/cov18 pair for run-to-run noise
run c2r_17b $B17 $O/ctl_comb.tsv $SP $HP FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a
run c2_18b $B18 $O/ctl_comb.tsv $SP $HP FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_STACKFILL_SOLO=0-8191:5a5a5a5a FNFUZZ_STACKFILL_SOLO_INFO=1
(cd $O; md5 *.out > MD5S.txt)
touch $O/DONE
echo "$(date "+%b %d %H:%M:%S") j468 done" >> $U/inflight.txt
