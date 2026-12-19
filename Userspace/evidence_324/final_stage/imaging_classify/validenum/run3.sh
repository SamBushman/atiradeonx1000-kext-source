#!/bin/sh
# fork G Dec 19: valid-argument confirming run v3 (cov binary with ARGSET/STACKSET), 100 trials per row, one process at a time.
ulimit -u 280; export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH; U=$HOME/rung3; O=$U/gleng_imaging_validenum/v3; C=$U/gleng_classify_11fe9981_img; S=$U/gleng_fz/GLEngine_stockcopy; I=$U/gleng_11fe9981/gleng_link/GLEngine_rebuilt; B=$U/fnf_F/fnfuzz_G_cov
mkdir -p $O; cd $O; md5 -q $B > binary_md5.txt; cp ../blocks.tsv blocks.tsv
FMT=1903,1904,1905,1906,1907,1908,1909,190a,80e0,80e1; TYP=1400,1401,1402,1403,1404,1405,1406; SZ=1,2,3,4,8,b
BASE="FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1 FNFUZZ_NANCANON=1 FNFUZZ_LISTUNINF=1 FNFUZZ_ALARM_US=1000000 FNFUZZ_LISTDIFFS=2"
for N in gleConvolutionFilter1D gleConvolutionFilter2D gleSeparableFilter2D gleImagingUnpackData gleImagingPackData; do
  case $N in
    gleImagingUnpackData|gleImagingPackData) AS="3:$FMT;4:$TYP;5:$FMT;6:$TYP"; SS="";;
    gleConvolutionFilter1D) AS="1:8010;3:$SZ;4:$FMT;5:$TYP;6:50002000"; SS="";;
    gleConvolutionFilter2D) AS="1:8010,8012;3:$SZ;4:$SZ;5:$FMT;6:$TYP;7:50002000"; SS="";;
    *) AS="1:8010,8012;3:$SZ;4:$SZ;5:$FMT;6:$TYP;7:50002000"; SS="0:50002000";;
  esac
  case $N in gleConvolutionFilter1D) OTH=gleConvolutionFilter2D;; gleConvolutionFilter2D|gleSeparableFilter2D) OTH=gleConvolutionFilter1D;; gleImagingUnpackData) OTH=gleImagingPackData;; *) OTH=gleImagingUnpackData;; esac
  cp $C/row.$N.tsv row.$N.tsv
  RO=$(sed -n 2p $C/row.$OTH.tsv | cut -f4)
  awk -F"\t" -v ro=$RO 'BEGIN{OFS="\t"} /^#/{print;next}{$4=ro;print}' row.$N.tsv > rot.$N.tsv
  echo "$(date +%T) $N head fill0 cov" >> progress.txt
  env $BASE FNFUZZ_STACKFILL=0 ${SS:+FNFUZZ_STACKSET=$SS} FNFUZZ_ARGSET="$AS" FNFUZZ_COVBLOCKS=$O/blocks.tsv FNFUZZ_COVOUT=$O/$N.covout $B row.$N.tsv $S $I 100 > $N.head0.out 2> $N.head0.err
  for F in 01010101 ffffffff; do echo "$(date +%T) $N head fill$F" >> progress.txt
    env $BASE FNFUZZ_STACKFILL=$F ${SS:+FNFUZZ_STACKSET=$SS} FNFUZZ_ARGSET="$AS" $B row.$N.tsv $S $I 100 > $N.head$F.out 2> $N.head$F.err; done
  echo "$(date +%T) $N rot" >> progress.txt
  env $BASE FNFUZZ_STACKFILL=0 ${SS:+FNFUZZ_STACKSET=$SS} FNFUZZ_ARGSET="$AS" $B rot.$N.tsv $S $I 100 > $N.rot.out 2> $N.rot.err
done
touch all.done
