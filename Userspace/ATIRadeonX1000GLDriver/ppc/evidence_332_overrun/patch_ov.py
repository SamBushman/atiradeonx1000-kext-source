import sys
p=sys.argv[1]
s=open(p).read()
hdr='''
/* H-diag (fork H, Dec 12): detect write-pass overrun of the ilRewriteForTextureState output buffer */
extern int write(int, const void *, unsigned long);
static char *H_base; static unsigned H_size; static unsigned H_calls, H_over, H_maxover;
static void H_hex(unsigned v, char *o){ int i; for(i=7;i>=0;i--){ o[i]="0123456789abcdef"[v&15]; v>>=4; } }
static void H_log(const char *tag, unsigned a, unsigned b, unsigned c){ char m[64]; int n=0; int i; for(i=0;tag[i];i++) m[n++]=tag[i]; m[n++]=' '; H_hex(a,m+n); n+=8; m[n++]=' '; H_hex(b,m+n); n+=8; m[n++]=' '; H_hex(c,m+n); n+=8; m[n++]='\\n'; write(2,m,n); }
'''
# insert header before the function containing ilRewriteForTextureState: put before first "/* ilRewriteForTextureState"
k=s.find('ilRewriteForTextureState')
# find start of the line comment preceding the definition
d=s.find('\nint ilRewriteForTextureState(')
if d<0: d=s.find('\nilRewriteForTextureState(')
assert d>0
s=s[:d]+hdr+s[d:]
a='  scanCursor = (uint *)_malloc(sizeBytes + 0x10);\n'
assert s.count(a)==1
s=s.replace(a,a+'  H_base=(char*)scanCursor; H_size=sizeBytes+0x10; H_calls++;\n')
b='''nextTokenSecondPass:
  (*(uint ******* *)((char *)ghidra_frame + 4)) = writeCursorNext;
'''
assert s.count(b)==1
s=s.replace(b,b+'''  if (H_base && (char*)writeCursorNext > H_base + H_size) { unsigned ov=(unsigned)((char*)writeCursorNext - (H_base + H_size)); H_over++; if (ov>H_maxover) { H_maxover=ov; H_log("H_OVER used/size/ov", (unsigned)((char*)writeCursorNext-H_base), H_size, ov); } }
''')
e='''  if (ilTokens + ilWordCount <= secondReadCursor) {
    sizeBytes = sizeBytes >> 2;
'''
assert s.count(e)==1
s=s.replace(e,e.replace('    sizeBytes','    H_log("H_END used/size/calls", (unsigned)((char*)writeCursorNext-H_base), H_size, H_calls);\n    sizeBytes'))
open(p,'w').write(s)
