#!/bin/sh
ulimit -u 280; PATH=/usr/local/bin:$PATH
U=$HOME/rung3; P=$U/proof_h; D=$P/dir300; O=$U/gleng_cand/patchfile_test; mkdir -p $O
HD=$U/gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed
B=$U/fnf_F/fnfuzz_cov_pf
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_ALARM_US=3000000 FNFUZZ_LISTCTX=1
export FNFUZZ_COVBLOCKS=$P/ext/gld_rz_blocks_true.tsv
printf '# fork G test: ffvpSetOutputRoute needs the byte at ctx+0x1868 != 0 (ctx = arena+0x1000)\nffvpSetOutputRoute\t*\t0x50002868\t1\t1\n' > $O/patch.tsv
rm -f $O/*.hits $O/*.tl
# (a) no patch
FNFUZZ_COVOUT=$O/a.hits FNFUZZ_TRIALLOG=$O/a.tl $B $D/gld_rz.tsv $P/stockcopy_gld $HD 50 @18,1 > $O/a.out 2>&1
# (b) with patch
FNFUZZ_PATCHFILE=$O/patch.tsv FNFUZZ_VERBOSE=1 FNFUZZ_COVOUT=$O/b.hits FNFUZZ_TRIALLOG=$O/b.tl $B $D/gld_rz.tsv $P/stockcopy_gld $HD 50 @18,1 > $O/b.out 2>&1
# (c) control: stock vs stock copy with the same patch
[ -f $P/stockcopy_glX ] || cp $P/stockcopy_gld $P/stockcopy_glX
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{print;next}{$4=$3; print}' $D/gld_rz.tsv > $O/gld_rz_same.tsv
FNFUZZ_PATCHFILE=$O/patch.tsv FNFUZZ_COVOUT=$O/c.hits FNFUZZ_TRIALLOG=$O/c.tl $B $O/gld_rz_same.tsv $P/stockcopy_gld $P/stockcopy_glX 50 @18,1 > $O/c.out 2>&1
# (d) bad patch must be a hard error, a patch for another function must not apply
printf 'ffvpSetOutputRoute\t*\t0x90000000\t1\t4\n' > $O/bad.tsv
FNFUZZ_PATCHFILE=$O/bad.tsv FNFUZZ_COVOUT=$O/d.hits $B $D/gld_rz.tsv $P/stockcopy_gld $HD 3 @18,1 > $O/d.out 2>&1
md5 $B $P/stockcopy_gld $HD > $O/md5.txt
touch $O/done
