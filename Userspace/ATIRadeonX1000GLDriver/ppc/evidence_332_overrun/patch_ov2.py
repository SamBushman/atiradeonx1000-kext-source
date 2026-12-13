import sys
p=sys.argv[1]; s=open(p).read()
a='''  case 0x28:
    readCursor = secondReadCursor + 1;
    constRecordPtr = (undefined4 *)'''
a2='''  case 0x28:
    secondReadCursor'''
i=s.find('case 0x28:\n    readCursor = secondReadCursor + 1;')
assert i>0, "no 0x28 write case"
ins='''case 0x28:
    { unsigned *H_b=(unsigned*)ilUsageStateBuffer; char m[16]; (void)m;
      H_log("H_0x28 buf22fc/featSel/buf2234", H_b[0x22fc/4], (unsigned)featureSelector, H_b[0x2234/4]);
      H_log("H_0x28 buf230c/legacy/oneWord ", H_b[0x230c/4], (unsigned)legacyShadowMode, (unsigned)oneWord);
      H_log("H_0x28 buf21d0/buf2204/buf220c", H_b[0x21d0/4], H_b[0x2204/4], H_b[0x220c/4]); }
    readCursor = secondReadCursor + 1;'''
s=s[:i]+ins+s[i+len('case 0x28:\n    readCursor = secondReadCursor + 1;'):]
open(p,'w').write(s)
