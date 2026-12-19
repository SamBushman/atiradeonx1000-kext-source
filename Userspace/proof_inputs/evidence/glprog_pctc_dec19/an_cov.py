import sys,re,os,collections,glob
D=sys.argv[1]; BT=sys.argv[2]   # dir, blocks file (remapped h)
B={}
for l in open(BT):
    p=l.rstrip('\n').split('\t')
    if len(p)>=2: B[p[0]]=set(p[1].split(','))
ID={}
for f in glob.glob(D+'/*.real.tsv'):
    for l in open(f):
        q=l.rstrip('\n').split('\t')
        if not l.startswith('#') and len(q)>=5 and q[0].isdigit(): ID[q[0]]=q[1]
def stats(f):
    if not os.path.exists(f): return None
    at=dt=0;s=[];r=[];d=[]
    for l in open(f,errors='replace'):
        if l.startswith(('AT','DT')):
            at+=1;dt+=l.startswith('DT');a=re.search(r'stock st=(\d+)',l);b=re.search(r'rebuilt st=(\d+)',l)
            s.append(int(a.group(1)) if a else -1);r.append(int(b.group(1)) if b else -1);d.append(l.startswith('DT'))
    return at,dt,s,r,d
def hits(cf,st):
    groups=collections.defaultdict(list);cur={}
    if not os.path.exists(cf): return {}
    for x in open(cf):
        q=x.split()
        if len(q)<4: continue
        r=q[0]
        if cur.get(r)!=q[1]: cur[r]=q[1]; groups[r].append([])
        groups[r][-1].append(q[-1])
    out={}
    for r,gl in groups.items():
        h=set()
        for t,sv in enumerate(st):
            if t>=len(gl): break
            h.update(gl[t] if sv==0 else gl[t][:-1])
        out[r]=h
    return out
tags=sorted({os.path.basename(f).rsplit('.',2)[0] for f in glob.glob(D+'/*.real.out')})
fun=collections.defaultdict(lambda:[set(),[]])
for t in tags:
    R,S,T=(stats(f'{D}/{t}.{m}.out') for m in ('real','sc','rot'))
    ok=sum(1 for x in R[2] if x==0)
    both=sum(1 for a,b,d in zip(T[2],T[3],T[4]) if a==0 and b==0 and d) if T else 0
    why=[]
    if R[0]<50: why.append('informative<50')
    if ok<20: why.append('stock-normal<20(%d)'%ok)
    if R[1]: why.append('realDT=%d'%R[1])
    if S[1]: why.append('scDT=%d'%S[1])
    if not T or T[1]<20 or both<20: why.append('rot not discriminating (DT %s both-normal %d)'%(T[1] if T else '-',both))
    h=hits(f'{D}/cov/{t}.real.covout',R[2])
    for r,hs in h.items():
        fun[r][0]|=hs if not why else set()
        fun[r][1].append((t,'ok' if not why else ';'.join(why),len(hs&B.get(r,set()))))
for r,(hs,L) in sorted(fun.items(),key=lambda x:int(x[0])):
    b=B.get(r,set())
    print("UNHIT",r,sorted(b-hs));print(r,ID.get(r,"?"),"blocks",len(b),'qualifying-hit',len(hs&b),'unhit',len(b-hs),'specs',len(L),'qual',sum(1 for x in L if x[1]=='ok'))
    for x in L:
        if x[1]!='ok': print('    ',x)
