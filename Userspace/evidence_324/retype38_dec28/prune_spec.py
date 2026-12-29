#!/usr/bin/env python3
"""prune_spec.py SPEC NAME [OUT]: keep only the `func NAME` blocks and the types they reference (transitively), in original order."""
import sys,re
src,name=sys.argv[1],sys.argv[2]
blocks=[];cur=None
for l in open(src):
    if l[0] not in ' \t' and l.strip():
        cur=[l.split()[0],l.split()[1],[l]];blocks.append(cur)
    elif cur is not None: cur[2].append(l)
types={b[1]:b for b in blocks if b[0]=='type'}
funcs=[b for b in blocks if b[0]=='func' and b[1]==name]
need=set();todo=[]
def refs(b):
    for l in b[2][1:]:
        t=l.split()
        if len(t)>=3 and t[0]=='ptr': yield t[2]
        elif len(t)>=4 and t[0]=='arg' and t[2]=='ptr': yield t[3]
for f in funcs: todo+=list(refs(f))
while todo:
    t=todo.pop()
    if t in need: continue
    if t not in types: sys.exit('undefined type '+t)
    need.add(t); todo+=list(refs(types[t]))
out=[b for b in blocks if (b[0]=='type' and b[1] in need) or (b[0]=='func' and b in funcs)]
open(sys.argv[3] if len(sys.argv)>3 else '/dev/stdout','w').write(''.join(''.join(b[2]) for b in out))
print(name,'funcs',len(funcs),'types',len(need),file=sys.stderr)
