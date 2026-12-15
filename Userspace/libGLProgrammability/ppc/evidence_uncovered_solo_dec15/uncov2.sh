# usage: uncov2.sh TAG LEDGER IMG2 ROWNAME TRIAL [nan]   gdb S vs IMG2 with the SWEEP env (default arena)
ulimit -u 280
TAG=$1; LED=$2; IMG2=$3; ROW=$4; T=$5
ST=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver
O=$HOME/rung3/fnf_F/d_ctl/uncov/$TAG; mkdir -p $O
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_ALARM_US=3000000
[ "$6" = nan ] && export FNFUZZ_NANMODE=1
cd $HOME/rung3/fnf_F
for w in S R; do
  printf "set confirm off\nset height 0\nbreak _exit\nrun\ninfo registers pc lr r1 r3\nbt 4\nx/6i \$pc-12\ndump binary memory $O/$w.arena 0x50000000 0x50020000\ndetach\nquit\n" > $O/g$w.cmd
  FNFUZZ_ONE=$w:$T gdb -batch -x $O/g$w.cmd --args ./fnfuzz_F344b $LED $ST $IMG2 150 $ROW > $O/$w.gdb 2>&1
done
FNFUZZ_ONE=S:$T FNFUZZ_ONERUN=1 ./fnfuzz_F344b $LED $ST $IMG2 150 $ROW 2>&1 | grep -a "^stock\|^rebuilt" | cut -c1-120 > $O/onerun.txt
cmp -l $O/S.arena $O/R.arena > $O/arena_cmp.txt; wc -l < $O/arena_cmp.txt
