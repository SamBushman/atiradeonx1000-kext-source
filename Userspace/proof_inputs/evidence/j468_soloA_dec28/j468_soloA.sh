export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
ulimit -u 280
U=$HOME/rung3; F=$U/fnf_F; O=$F/h7/soloctl; mkdir -p $O
B17=$U/g181_g1/fnfuzz_stubfn_cov17; B18=$U/g181_g1/fnfuzz_stubfn_cov18
D=$F/d_solo/img_gld; P=$D/pppppppppppppppppppppp; Q=$D/qqqqqqqqqqqqqqqqqqqqqq
[ "$(md5 -q $B17)" = c6c4a6f9c687102ae0343ac3ede88107 ] || { echo wrong-cov17 > $O/INVALID; exit 1; }
[ "$(md5 -q $B18)" = d159df0b96d077d6fbf9eed03e006532 ] || { echo wrong-cov18 > $O/INVALID; exit 1; }
[ "$(md5 -q $P)" = f49de2802e7921312d5ad4277b4d1644 ] || { echo wrong-p > $O/INVALID; exit 1; }
[ "$(md5 -q $Q)" = 02e803ffc69c846a3f9aebcc6406b390 ] || { echo wrong-q > $O/INVALID; exit 1; }
for f in ctl_head ctl_copy; do cp $F/h7/soloctl_in/$f.tsv $O/$f.tsv; done
[ "$(md5 -q $O/ctl_head.tsv)" = 1dd37541d44f1d3719bf52a4a164f225 ] || { echo wrong-ctl_head > $O/INVALID; exit 1; }
[ "$(md5 -q $O/ctl_copy.tsv)" = 6f3399053bdfdf15195701c6b03dfbb1 ] || { echo wrong-ctl_copy > $O/INVALID; exit 1; }
echo "$(date "+%b %d %H:%M:%S") pid=$$ j468 H: SOLO discrimination control A (coordinator ruling Dec 28 option C): GLDriver injected positive control gld_isStampRetired (patched stock copy p f49de280, patched head copy q 02e803ff, ledgers ctl_head 1dd37541 / ctl_copy 6f339905), C2'/C3'/C4', cov17 c6c4a6f9 vs cov18 d159df0b, 60 trials, no capture" >> $U/inflight.txt
BASE="FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000"
run() { T=$1; BIN=$2; LED=$3; A=$4; B=$5; shift 5; env $BASE "$@" sh -c "$BIN $LED $A $B 60 > $O/$T.out 2> $O/$T.err; echo \$? > $O/$T.rc"; }
# C2' reference: cov17 old path with the second fill, flag lines expected
run c2r_17 $B17 $O/ctl_head.tsv $P $Q FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a
# C2': cov18 whole-range SOLO with the same word must give the same flag lines
run c2_18 $B18 $O/ctl_head.tsv $P $Q FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_STACKFILL_SOLO=0-8191:5a5a5a5a FNFUZZ_STACKFILL_SOLO_INFO=1
# C3': null control, SOLO word == base word 0 (cov17 with STACKFILL2=0 as reference): 0 flag lines
run c3_18 $B18 $O/ctl_head.tsv $P $Q FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_STACKFILL_SOLO=0-100:0
run c3r_17 $B17 $O/ctl_head.tsv $P $Q FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=0
# C4': stock-copy vs stock-copy (patched p vs p): SOLO whole range vs old path, equal flag counts
run c4_18 $B18 $O/ctl_copy.tsv $P $P FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_STACKFILL_SOLO=0-8191:5a5a5a5a
run c4_17 $B17 $O/ctl_copy.tsv $P $P FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a
# repeat of the cov17/cov18 pair for run-to-run noise
run c2r_17b $B17 $O/ctl_head.tsv $P $Q FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a
run c2_18b $B18 $O/ctl_head.tsv $P $Q FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_STACKFILL_SOLO=0-8191:5a5a5a5a FNFUZZ_STACKFILL_SOLO_INFO=1
(cd $O; md5 *.out > MD5S.txt)
touch $O/DONE
echo "$(date "+%b %d %H:%M:%S") j468 done" >> $U/inflight.txt
