import sys
p=sys.argv[1]; s=open(p).read()
# ring storage after H_log definition
k=s.find('static void H_log(')
j=s.find('\n',k)
s=s[:j+1]+'static unsigned H_rRd[96],H_rOp[96],H_rWr[96]; static int H_rn;\n'+s[j+1:]
a='  if (H_base && (char*)writeCursorNext > H_base + H_size) {'
assert s.count(a)==1
s=s.replace(a,'  if (H_base && H_rn<96) { H_rRd[H_rn]=(unsigned)(secondReadCursor-ilTokens); H_rOp[H_rn]=(secondReadCursor<ilTokens+ilWordCount)?(*secondReadCursor&0xffff):0xffff; H_rWr[H_rn]=(unsigned)((char*)writeCursorNext-H_base); H_rn++; }\n'+a)
# reset ring when a new compile starts (after malloc line)
b='  H_base=(char*)scanCursor; H_size=sizeBytes+0x10; H_calls++;\n'
assert s.count(b)==1
s=s.replace(b,b.replace('H_calls++;','H_calls++; H_rn=0;'))
# dump at excess
c='for (H_i=0; H_i<(int)ilWordCount; H_i++) H_log("H_TOK", (unsigned)H_i, (unsigned)ilTokens[H_i], 0); }'
assert s.count(c)==1
d=('for (H_i=0; H_i<(int)ilWordCount; H_i++) H_log("H_TOK", (unsigned)H_i, (unsigned)ilTokens[H_i], 0);'
   ' for (H_i=0; H_i<H_rn; H_i++) H_log("H_RING rd/op/wr", H_rRd[H_i], H_rOp[H_i], H_rWr[H_i]);'
   ' { unsigned *H_s=(unsigned*)&ilUsageState; static const unsigned H_offs[]={0x22fc,0x230c,0x21d0,0x21d4,0x21d8,0x21f0,0x21f4,0x21f8,0x21fc,0x2204,0x220c,0x2214,0x2218,0x221c,0x2220,0x2234,0x2310,0x2200,0x2208,0x2210,0x2300,0x2304,0x2308,0x2314}; for (H_i=0; H_i<24; H_i++) H_log("H_ST off/val", H_offs[H_i], H_s[H_offs[H_i]/4], 0); H_log("H_SIZES size/cnt", H_size, (unsigned)ilWordCount, 0); } }')
s=s.replace(c,d)
open(p,'w').write(s)
