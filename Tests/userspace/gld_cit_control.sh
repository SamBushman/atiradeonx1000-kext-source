cd $HOME/rung3/fnf_F
B=$HOME/rung3/gld_r3parity/gld_link/ATIRadeonX1000GLDriver_renamed; BAD=e4k/gld_cit_bad.bin
cp $B $BAD
OFF=$((1937408 + 0x1e8a38 - 0x1d9000 + 10*36 + 3))   # low byte of the big-endian word field14 of entry 10
cur=`dd if=$BAD bs=1 skip=$OFF count=1 2>/dev/null | od -An -tu1 | tr -d ' '`
new=$(( (cur ^ 1) & 255 ))
printf "entry10 field14 low byte at file offset $OFF: $cur -> $new\n"
printf "\\$(printf '%03o' $new)" | dd of=$BAD bs=1 seek=$OFF conv=notrunc 2>/dev/null
cmp -l $B $BAD | head -3
FZ=$PWD/fnfuzz_E4; S=/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_PROFILE=graph FNFUZZ_GRAPHSPEC=e4k/gld_cit_spec.txt FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_gld.tsv
echo "## patched-image control (in-domain spec, expect DIFF)"; $FZ e4k/g8.tsv $S $BAD 1000 2>&1 | grep -aE '^(DIFF|UNINF|fnfuzz:|RESULT)' | cut -c1-300
echo CITCTLDONE
