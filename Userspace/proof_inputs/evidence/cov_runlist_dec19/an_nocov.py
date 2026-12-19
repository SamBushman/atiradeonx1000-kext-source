import sys,re,os,collections
D=sys.argv[1]
tags=sorted({f.rsplit('.',2)[0] for f in os.listdir(D) if f.endswith('.out')})
def st(f):
    if not os.path.exists(f): return None
    at=dt=0;s=[];r=[];d=[]
    for l in open(f,errors='replace'):
        if l.startswith(('AT','DT')):
            at+=1;dt+=l.startswith('DT');a=re.search(r'stock st=(\d+)',l);b=re.search(r'rebuilt st=(\d+)',l)
            s.append(int(a.group(1)) if a else -1);r.append(int(b.group(1)) if b else -1);d.append(l.startswith('DT'))
    return at,dt,s,r,d
for t in tags:
    R,S,T=(st(f'{D}/{t}.{m}.out') for m in ('real','sc','rot'))
    if not R: print(t,'NOREAL');continue
    ok=sum(1 for x in R[2] if x==0)
    both=sum(1 for a,b,d in zip(T[2],T[3],T[4]) if a==0 and b==0 and d) if T else -1
    print(t,'trials',R[0],'realDT',R[1],'scDT',S[1] if S else '-','stockNormal',ok,'rotDT',T[1] if T else '-','rotBothNormalDT',both)
