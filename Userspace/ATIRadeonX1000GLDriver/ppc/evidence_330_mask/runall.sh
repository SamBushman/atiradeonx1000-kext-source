cd $HOME/rung3/h_ov/r330; . ./env.sh
run(){ tag=$1; led=$2; img=$3; mask=$4; export FNFUZZ_MASKWORDS=$mask; $FZ $led $S $img 300 gld_initContextHardwareState > R_$tag.txt 2>&1; echo "== $tag mask=$mask"; grep -a "^DIFF\|^fnfuzz:\|^RESULT" R_$tag.txt | cut -c1-250; }
M=c2c8,abc0,abd0,ac5c,acc4
run copy_B led_copy.tsv $PWD/stock_copy $M
run mismatch_B led_mismatch.tsv $D $M
run unfixed_c2c8 led_unfixed.tsv $U c2c8
run unfixed_B led_unfixed.tsv $U $M
run dso_wo_abc0 led_dso334.tsv $D c2c8,abd0,ac5c,acc4
run dso_wo_abd0 led_dso334.tsv $D c2c8,abc0,ac5c,acc4
run dso_wo_ac5c led_dso334.tsv $D c2c8,abc0,abd0,acc4
run dso_wo_acc4 led_dso334.tsv $D c2c8,abc0,abd0,ac5c
echo ALLDONE
