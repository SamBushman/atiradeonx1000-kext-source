import re,os,sys,collections
tag=sys.argv[1]; blocks=sys.argv[2]
B={}
for l in open(blocks):
    p=l.split()
    if len(p)>=2: B[p[0]]=set(p[1].split(','))
def res(mode,spec):
    P=f'out_{tag}_{mode}/{spec}.out'; C=f'cov_{tag}_{mode}/{spec}.covout'
    if not os.path.exists(P): return None
    at=dt=0; st={}
    for l in open(P,errors='replace'):
        if l.startswith(('AT','DT')):
            at+=1; dt+=l.startswith('DT'); a=re.search(r'stock st=(\d+)',l); t=int(re.search(r'trial (\d+)',l).group(1)); st[t]=int(a.group(1)) if a else -1
    hits=collections.defaultdict(set); ok=0
    if os.path.exists(C):
        groups=collections.defaultdict(list); cur={}
        for x in open(C):
            q=x.split()
            if len(q)<4: continue
            rid={'9001':'fi01','9002':'fi02','9003':'fi03'}.get(q[0],q[0])
            if cur.get(rid)!=q[1]: cur[rid]=q[1]; groups[rid].append([])
            groups[rid][-1].append(q[-1])
        for rid,gl in groups.items():
            for t,sv in st.items():
                if t>=len(gl): continue
                if sv==0: hits[rid].update(gl[t])
                else: hits[rid].update(gl[t][:-1])
        ok=sum(1 for v in st.values() if v==0)
    return at,dt,hits,ok
specs=[l.split()[2] for l in open(f'{tag}_cmds_f358.tsv')] if os.path.exists(f'{tag}_cmds_f358.tsv') else []
U=collections.defaultdict(set); bad=[]
for l in open(f'{tag}_cmds_f358.tsv'):
    spec=re.search(r'(fr_\w+\.spec)',l).group(1)
    R,S,T=res('f358',spec),res('sc',spec),res('rot',spec)
    if not(R and S and T): bad.append((spec,'missing')); continue
    okc=R[0]>=100 and S[0]>=100 and R[1]==0 and S[1]==0 and T[1]>0 and R[3]>0
    flag='ok' if okc else 'FAIL'
    print(spec,'real AT/DT',R[:2],'stock-ok',R[3],'sc',S[:2],'rot',T[:2],flag)
    if okc:
        for rid,h in R[2].items(): U[rid]|=h
    else: bad.append(spec)
for rid,h in U.items():
    b=B.get(rid,set()); print(rid,'hit',len(h&b),'of',len(b),'unhit',len(b-h),'UNHIT',','.join(sorted(b-h)))
print('bad',bad)
