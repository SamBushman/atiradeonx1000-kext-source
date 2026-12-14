# cit.sh IMG TRIAL : print malloc sizes inside gld_createInternalTexture
im=$1; t=$2
A=`FNFUZZ_ONE=$im:$t gdb -batch -x g1.cmd --args ../fnfuzz_F led_cit.tsv $S $B 150 gld_createInternalTexture 2>&1 | grep -a " at 0x" | head -1 | sed "s/.* at \(0x[0-9a-f]*\) .*/\1/"`
cat > g_cit_$im.cmd <<EOT
break *$A
run
break malloc
continue
info registers r3
continue
info registers r3
quit
EOT
echo "$im trial $t:"; FNFUZZ_ONE=$im:$t gdb -batch -x g_cit_$im.cmd --args ../fnfuzz_F led_cit.tsv $S $B 150 gld_createInternalTexture 2>&1 | grep -a "^r3 " | cut -c1-60
