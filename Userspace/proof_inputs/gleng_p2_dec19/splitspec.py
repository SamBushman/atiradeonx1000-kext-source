#!/usr/bin/env python3
"""splitspec.py SPEC: the harness keeps only 16 `func` alternatives per function name; split a spec with more into SPEC (first half) and SPEC_b (rest), same types in both."""
import sys,re
p=sys.argv[1]; t=open(p).read().split('\n')
i=next(k for k,l in enumerate(t) if l.startswith('func '))
head=t[:i]; blocks=[]; cur=None
for l in t[i:]:
    if l.startswith('func '): cur=[l]; blocks.append(cur)
    elif cur is not None and l.strip(): cur.append(l)
n=len(blocks); half=(n+1)//2
for name,bs in ((p,blocks[:half]),(p.replace('.spec','_b.spec'),blocks[half:])):
    if bs: open(name,'w').write('\n'.join(head+[l for b in bs for l in b])+'\n'); print(name,len(bs))
