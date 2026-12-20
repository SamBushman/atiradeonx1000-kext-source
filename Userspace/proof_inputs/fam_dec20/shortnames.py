#!/usr/bin/env python3
"""shortnames.py SPEC...: rename every type name longer than 31 chars (fnfuzz name buffer is 32 bytes incl NUL) to <first 20>_<8-hex md5>, consistently; in place."""
import sys,re,hashlib
for f in sys.argv[1:]:
    s=open(f).read()
    names=set(re.findall(r'(?m)^type (\S+)',s))
    long=[n for n in names if len(n)>31]
    for n in sorted(long,key=len,reverse=True):
        new=n[:20]+'_'+hashlib.md5(n.encode()).hexdigest()[:8]
        assert new not in names
        s=re.sub(r'(?<![\w])'+re.escape(n)+r'(?![\w])',new,s)
    open(f,'w').write(s)
    print(f,len(long),'renamed')
