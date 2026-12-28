#!/usr/bin/env python3
"""build_overlay.py BASE.spec ROWSDIR OUT.spec : replace every `func NAME` block of BASE whose NAME has a ROWSDIR/NAME.func file by that file's content (the file holds one or more `func NAME` blocks and any `type` lines they need, types are hoisted before the first func of BASE)."""
import sys,os,re
base,rd,out=sys.argv[1:4]
L=open(base).read().split('\n')
mine={f[:-5]:open(os.path.join(rd,f)).read() for f in os.listdir(rd) if f.endswith('.func')}
# split base into preamble (up to first func) and func blocks
i=next(k for k,l in enumerate(L) if l.startswith('func '))
pre=L[:i]; blocks=[]; cur=None
for l in L[i:]:
    if l.startswith('func '): cur=[l]; blocks.append(cur)
    elif cur is not None: cur.append(l)
def clone(src,new,subs):
    t=[];on=False
    for l in L:
        if l.startswith('type '+src+' '): on=True; t.append(l.replace(src,new,1)); continue
        if on and (l.startswith('type ') or l.startswith('func ')): break
        if on: t.append(l)
    # repeated field lines: later subs replace matching lines
    out=[]
    adds=[b for a,b in subs if a=='+']; subs=[x for x in subs if x[0]!='+']
    for l in t:
        for a,b in subs:
            if l.strip().startswith(a): l=b if b else None; break
        if l is not None: out.append(l)
    return out+adds
types=[]; funcs=[]
for n,t in mine.items():
    tl=[];fl=[]
    for l in t.split('\n'):
        if l.startswith('@clone '):
            tok=l.split(); pend=(tok[1],tok[2],[]); tl.append(pend); continue
        if l.startswith('@add '):
            pend[2].append(('+', '  '+l[5:].strip())); continue
        if l.startswith('@sub '):
            a_,b_=l[5:].split('=>',1); pend[2].append((a_.strip(), None if b_.strip()=='-' else '  '+b_.strip())); continue
        (fl if (fl or l.startswith('func ')) else tl).append(l)
    for x in tl:
        types+= clone(*x) if isinstance(x,tuple) else [x]
    funcs+=fl
o=pre+types
seen=set()
for b in blocks:
    n=b[0].split()[1]
    if n in mine: continue
    o+=b
o+=funcs
open(out,'w').write('\n'.join(o)+'\n')
print(len(mine),'rows replaced')
import subprocess,sys as _s,os as _o
_r=subprocess.run([_s.executable,_o.path.join(_o.path.dirname(_o.path.abspath(__file__)),'..','spec_lint_dec28','spec_lint.py'),out])
if _r.returncode: print('spec_lint FAILED: spec NOT to be handed to H'); _s.exit(1)
