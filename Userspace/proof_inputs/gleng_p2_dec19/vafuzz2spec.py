#!/usr/bin/env python3
"""vafuzz2spec.py JSON FUNC OUTSPEC COMMENT [ARGKINDS...]: turn a vafuzz corpus into a fnfuzz graph spec (one `func` alternative per corpus entry).
Emulator stubs for callback slots become `fnq OFF IDX 0` (returns 0) or `fnqp OFF IDX VRET` (returns a fresh 0x2000-byte node) for stubs that returned non-zero.
ARGKINDS: for each extra arg, 'pick' (taken from the state) or a literal 'ptr BUF' line."""
import sys,json,re
j=json.load(open(sys.argv[1])); func=sys.argv[2]; out=sys.argv[3]; comment=sys.argv[4]; ak=sys.argv[5:]
o=['# '+comment,'type VRET 0x2000']+([] if not any('BUF' in a for a in ak) else ['type BUF 0x400','  set 0x0 0x01020304'])
slots=sorted(j['fnoffs'])
for n,c in enumerate(j['corpus']):
    t=c['text']
    t=re.sub(r'\bCTX\b','VC%d'%n,t); t=re.sub(r'\bPB([0-9a-f]+)\b',r'VP%d_\1'%n,t)
    L=[]
    for ln in t.split('\n'):
        m=re.match(r'  set 0x([0-9a-f]+) 0x([0-9a-f]+)$',ln)
        if m and int(m.group(1),16) in slots and m.group(2) in ('2d10','19f9c','19fa4'):
            off=int(m.group(1),16); idx=slots.index(off)
            L.append('  fnqp 0x%x %d VRET'%(off,idx) if m.group(2)!='2d10' and idx==0 else '  fnq 0x%x %d 0'%(off,idx))
        else: L.append(ln)
    o+=L
    o+=['func '+func,'  arg 0 ptr VC%d'%n]
    for k,a in enumerate(ak):
        if a=='pick':
            v=c['state'].get("('a', %d)"%k); o.append('  arg %d pick %s'%(k+1,v))
        else: o.append('  arg %d %s'%(k+1,a))
open(out,'w').write('\n'.join(o)+'\n'); print(len(j['corpus']),'alternatives')
