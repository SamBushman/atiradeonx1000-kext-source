# gdb_arena.sh LEDGER FUNC TRIAL S_ADDR R_ADDR
ulimit -u 280
R=$HOME/rung3; cd $R/g181; mkdir -p ar
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_ARENA_KB=512 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_FLOATARGS=1 FNFUZZ_ALARM_US=2000000
ST=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; HD=$R/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed
L=$1; F=$2; T=$3
for w in S R; do
  if [ $w = S ]; then A=$4; else A=$5; fi
  cat > gdba_$w.cmd <<EOF
set confirm off
set height 0
break *$A
run
dump binary memory ar/${F}_${w}_pre.bin 0x50000000 0x50080000
set \$ra = \$lr
tbreak *\$ra
continue
dump binary memory ar/${F}_${w}_post.bin 0x50000000 0x50080000
detach
quit
EOF
  FNFUZZ_ONE=$w:$T gdb -batch -x gdba_$w.cmd --args $R/fnf_F/fnfuzz_F344 $L $ST $HD 12 $F > ar/${F}_$w.log 2>&1
done
ls -l ar/${F}_*.bin | awk '{print $5,$9}'
for k in pre post; do echo "== $k S-vs-R differing bytes: $(cmp -l ar/${F}_S_$k.bin ar/${F}_R_$k.bin | wc -l)"; done
echo "== S pre->post changed bytes: $(cmp -l ar/${F}_S_pre.bin ar/${F}_S_post.bin | wc -l)  R: $(cmp -l ar/${F}_R_pre.bin ar/${F}_R_post.bin | wc -l)"
echo "== S-vs-R post differing offsets (first 40):"; cmp -l ar/${F}_S_post.bin ar/${F}_R_post.bin | head -40 | awk '{printf "%x:%s/%s ", $1-1, $2, $3} END{print ""}'
