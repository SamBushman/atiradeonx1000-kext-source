#!/usr/bin/env python3
"""ctxcensus.py: which GL-context pointer fields (ctx+OFF holding a pointer) do the Exec/ListExec bodies dereference, how many rows use each, max inner offset."""
import re,os,collections,sys
sys.argv=['x']
src=open('gen_exec.py').read().split("rows={}")[0]
exec(src)
rows=[l.rstrip('\n').split('\t')[1] for l in open('fam_gleng_exec.chunks.tsv')]
P=re.compile(r'\(\*\(\w+ \*\)\((\w+) \+ (0x[0-9a-f]+|\d+)\) \+ (0x[0-9a-f]+|\d+)\)')
cnt=collections.Counter(); mx=collections.defaultdict(int)
for n in rows:
    b=BODY.get(n)
    if not b: continue
    seen=set()
    for m in P.finditer(b[2]):
        if m.group(1) not in ('glContext','ctx','context','gc'): continue
        o=int(m.group(2),0); k=int(m.group(3),0)
        if o<0x100 or o in (0x4a10,0x7574): continue
        mx[o]=max(mx[o],k); seen.add(o)
    for o in seen: cnt[o]+=1
for o,c in cnt.most_common(int(os.environ.get('N','40'))): print('0x%x rows=%d maxinner=0x%x'%(o,c,mx[o]))
