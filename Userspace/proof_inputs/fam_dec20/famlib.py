"""famlib.py (fork F, Dec 20): decompiled-prototype + body reader shared by the family generators. ptr_params(corpus_dir, name) -> (params, types, set of params the BODY dereferences)."""
import re,glob,os
_cache={}
def load(corpus_ppc_dir):
    if corpus_ppc_dir in _cache: return _cache[corpus_ppc_dir]
    d={}
    for f in sorted(glob.glob(os.path.join(corpus_ppc_dir,'part_*.c'))):
        t=open(f,errors='replace').read()
        for m in re.finditer(r'^[^\n(;{}]*?\b(\w+)\(([^)\n]*)\)[ \t]*\n((?:  [^\n]*;\n)*)\{\n(.*?)\n\}\n',t,re.M|re.S):
            n=m.group(1)
            if n in d: continue
            ps=[p.strip().split()[-1].lstrip('*') for p in m.group(2).split(',') if p.strip()]
            if m.group(2).strip() and not ps: ps=[]
            ty={}
            for dd in m.group(3).split(';\n'):
                dd=dd.strip().replace('*',' * ')
                mm=re.match(r'(.*?)(\w+)$',dd)
                if mm: ty[mm.group(2)]=dd
            d[n]=(ps,ty,m.group(4))
    _cache[corpus_ppc_dir]=d; return d
def deref(body,p):
    p=re.escape(p)
    pats=[r'\*\s*\)\s*\(?\s*%s\b'%p, r'\*\s*\)\s*\(\s*\(?\s*\w+\s*\*?\s*\)?\s*%s\b'%p, r'\b%s\s*\['%p, r'(?<![\w])\*\s*%s\b'%p, r'\(\s*%s\s*[+\-]'%p, r'\b%s\s*->'%p]
    return any(re.search(x,body) for x in pats)
def ptr_params(d,name):
    if name not in d: return None
    ps,ty,body=d[name]
    return ps,ty,{p for p in ps if deref(body,p)}
