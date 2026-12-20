import re,bisect,sys,collections
dis,nm,out=sys.argv[1:4]
syms=[]
for l in open(nm):
    p=l.split()
    if len(p)==3 and re.match(r'[0-9a-f]{8}$',p[0]) and p[1] in 'tTsS': syms.append((int(p[0],16),p[2]))
syms.sort(); st=[s[0] for s in syms]
def own(a):
    i=bisect.bisect_right(st,a)-1; return syms[i][1] if i>=0 else None
stubs={}
calls=collections.defaultdict(set)
ins=[]
for l in open(dis,errors='replace'):
    m=re.match(r'([0-9a-f]{8})\t(bl?|bla?)\t0x([0-9a-f]+)\s*(;\s*(.*))?',l)
    if not m: continue
    a=int(m.group(1),16); t=int(m.group(3),16); c=m.group(5) or ''
    if 'symbol stub for: ' in c: stubs[t]=c.split('stub for: ')[1].strip(); ins.append((a,('S',stubs[t]))); continue
    ins.append((a,('A',t)))
for a,(k,t) in ins:
    f=own(a)
    if not f: continue
    if k=='S': calls[f].add(t)
    else:
        g=own(t)
        if g and g!=f: calls[f].add(g)
rev=collections.defaultdict(set)
for f,cs in calls.items():
    for c in cs: rev[c].add(f)
def up(seed):
    seen=set(); q=[seed]
    while q:
        x=q.pop()
        for y in rev.get(x,()):
            if y not in seen: seen.add(y); q.append(y)
    return seen
A=up('_glgProcessPixels'); B=up('gld_readbackTextureLevel')
direct=sorted(rev['_glgProcessPixels']); 
open(out+'_direct_glgProcessPixels.txt','w').write('\n'.join(direct)+'\n')
open(out+'_closure_glgProcessPixels.txt','w').write('\n'.join(sorted(A))+'\n')
open(out+'_closure_readback.txt','w').write('\n'.join(sorted(B))+'\n')
print(len(direct),len(A),len(B),'texsub in A:', 'glTexSubImage_impl' in A,'in B','glTexSubImage_impl' in B)
print('direct',direct); print('readback direct callers',sorted(rev['gld_readbackTextureLevel']))
