import sys,collections
src=open('predeq4.py').read().replace("\nmain()\n","\n")
sys.argv=['x']+sys.argv[1:]
exec(src)
sd,rd,outp=sys.argv[1:4]
S=parse(sd); R=parse(rd)
def rv(w):
    v=w.r['r3']
    if isinstance(v,int): return ('c',v)
    if isinstance(v,U): return flat(v.o)
    return ('ANON',)
def leaves(code):
    w=Walk(code,[None]*8); out=set(); trunc=False
    # explore all paths, record r3 at each ret leaf
    work=[w]; n=0
    while work:
        x=work.pop(); n+=1
        if n>3000: trunc=True; break
        res=x.walk()
        if res is None:
            if x.stop=='LOOPCUT': continue
            if x.stop is not None and x.stop!='FELLOFF': trunc=True
            out.add(rv(x))
        else: work.extend(res)
    return out,trunc
rows=[]
import time
for n in S:
    m=n if n in R else None
    if not m or not S[n] or not R[m]: continue
    if len(S[n])>400 or len(R[m])>400: continue
    try:
        a,ta=leaves(S[n]); b,tb=leaves(R[m])
    except Exception as e: continue
    if ta or tb: st='TRUNC'
    elif a==b: st='SAME'
    elif any(x==('ANON',) for x in a|b): st='ANON'
    else: st='DIFF'
    rows.append((n,st,sorted(a,key=repr)[:4],sorted(b,key=repr)[:4]))
c=collections.Counter(r[1] for r in rows); print(c)
with open(outp,'w') as o:
    for n,st,a,b in rows:
        if st in ('DIFF',): o.write('%s\t%s\tS=%s\tR=%s\n'%(n,st,a,b))
