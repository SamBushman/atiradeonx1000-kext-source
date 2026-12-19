#!/bin/sh
# fork G Dec 19: valid-argument confirming run for the 5 imaging ctx30 rows (one process at a time, 40 trials, 1 s alarm). v2: enums, sizes <= 11 (the Exec's checks) and an arena image pointer.
ulimit -u 280; export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; O=$U/gleng_imaging_validenum; C=$U/gleng_classify_11fe9981_img; S=$U/gleng_fz/GLEngine_stockcopy; I=$U/gleng_11fe9981/gleng_link/GLEngine_rebuilt; B=$U/fnf_F/fnfuzz_G_argset
cd $O; md5 -q $B > binary_md5.txt
FMT=1903,1904,1905,1906,1907,1908,1909,190a,80e0,80e1; TYP=1400,1401,1402,1403,1404,1405,1406; SZ=1,2,3,4,8,b
BASE="FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=1000000 FNFUZZ_STACKFILL=0 FNFUZZ_LISTDIFFS=2"
[ -f stockcopy ] || cp $S stockcopy
for N in gleConvolutionFilter1D gleConvolutionFilter2D gleSeparableFilter2D gleImagingUnpackData gleImagingPackData; do
  case $N in
    gleImagingUnpackData|gleImagingPackData) AS="3:$FMT;4:$TYP;5:$FMT;6:$TYP";;
    gleConvolutionFilter1D) AS="1:8010;3:$SZ;4:$FMT;5:$TYP;6:50002000";;
    *) AS="1:8010,8012;3:$SZ;4:$SZ;5:$FMT;6:$TYP;7:50002000";;
  esac
  cp $C/row.$N.tsv row.$N.tsv; awk -F"\t" 'BEGIN{OFS="\t"} /^#/{print;next}{$4=$3;print}' row.$N.tsv > rowsame.$N.tsv
  echo "$(date +%T) $N head" >> progress.txt
  env $BASE FNFUZZ_ARGSET="$AS" $B row.$N.tsv $S $I 40 > $N.head.out 2> $N.head.err
  echo "$(date +%T) $N same" >> progress.txt
  env $BASE FNFUZZ_ARGSET="$AS" $B rowsame.$N.tsv $S stockcopy 40 > $N.same.out 2> $N.same.err
done
touch all.done
