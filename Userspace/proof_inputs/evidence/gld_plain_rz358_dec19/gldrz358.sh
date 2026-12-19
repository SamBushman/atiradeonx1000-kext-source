cd $HOME/rung3/fnf_F
O=d_gldrz358; mkdir -p $O; L=$HOME/rung3/g181/gldF358/six_f358.tsv
ST=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver; IM=$HOME/rung3/gld_f358/gld_link/ATIRadeonX1000GLDriver_renamed
[ "$(md5 -q $IM)" = 7b1e5f114ff913ba942d148336be875e ] || { echo wrong-image > $O/ABORT; exit 1; }
[ "$(md5 -q $ST)" = 5d63b5e3d86e770daa6aee657bc784c2 ] || { echo wrong-stock > $O/ABORT; exit 1; }
[ "$(md5 -q fnfuzz_F344)" = 81bee386609aa0b006482ed1c6690ed1 ] || { echo wrong-bin > $O/ABORT; exit 1; }
cp $L $O/real.tsv
awk -F"\t" 'BEGIN{OFS="\t"} /^#/{print $1,$2,$3,$3; next}{$4=$3; print}' $O/real.tsv > $O/copy.tsv
awk -F"\t" 'BEGIN{OFS="\t"} /^#/{next}{n++;r[n]=$0;o[n]=$4} END{for(i=1;i<=n;i++){split(r[i],f,"\t");f[4]=o[i%n+1];print f[1],f[2],f[3],f[4],f[5],f[6],f[7]}}' $O/real.tsv > $O/rot.body
(grep "^#" $O/real.tsv; cat $O/rot.body) > $O/rot.tsv; rm $O/rot.body
ulimit -u 280
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_ARENA_KB=512 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_FLOATARGS=1 FNFUZZ_ALARM_US=2000000
CP=$HOME/rung3/proof_h/stockcopy_gld
[ "$(md5 -q $CP)" = 5d63b5e3d86e770daa6aee657bc784c2 ] || { echo wrong-copy > $O/ABORT; exit 1; }
: > $O/summary.txt
for m in real copy rot; do IMG=$IM; [ $m = copy ] && IMG=$CP; ./fnfuzz_F344 $O/$m.tsv $ST $IMG 150 > $O/$m.out 2> $O/$m.err; echo "$m rc=$? $(grep -a '^fnfuzz:' $O/$m.out | cut -c1-140)" >> $O/summary.txt; done
: > $O/DONE
