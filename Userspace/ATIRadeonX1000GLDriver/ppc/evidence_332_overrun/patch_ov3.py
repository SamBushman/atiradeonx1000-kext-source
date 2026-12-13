import sys
p=sys.argv[1]; s=open(p).read()
k='    H_log("H_END used/size/calls"'
i=s.find(k); assert i>0
j=s.find('\n',i)
add='''
    if ((unsigned)((char*)writeCursorNext-H_base) > H_size-0x10) { int H_i; H_log("H_EXCESS tokens", (unsigned)ilWordCount, 0, 0); for (H_i=0; H_i<(int)ilWordCount; H_i++) H_log("H_TOK", (unsigned)H_i, (unsigned)ilTokens[H_i], 0); }'''
s=s[:j]+add+s[j:]
open(p,'w').write(s)
