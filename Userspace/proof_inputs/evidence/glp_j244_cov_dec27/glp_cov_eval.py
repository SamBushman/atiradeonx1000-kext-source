import re,sys,collections
d=sys.argv[1]
B={}
for l in open(sys.argv[2]):
    p=l.rstrip('\n').split('\t'); B[p[0]]=set(p[1].split(','))
ID={}
for l in open(sys.argv[3]):
    p=l.rstrip('\n').split('\t')
    if not p[0].startswith('#'): ID[p[1]]=p[0]
pat=re.compile(r'AT (\S+)\s+trial (\d+) mode \d+: stock st=(\d+) r3=(\w+) dg=(\w+) \| rebuilt st=(\d+) r3=(\w+) dg=(\w+)')
for n,i in ID.items():
    try: lines=[pat.match(l) for l in open('%s/%s.real.out'%(d,n),errors='replace')]
    except Exception as e: print(n,'noout'); continue
    tr=[m for m in lines if m and m.group(1)==n]
    dt=sum(1 for m in tr if m.group(3)!=m.group(6) or m.group(4)!=m.group(7) or m.group(5)!=m.group(8))
    s0=sum(1 for m in tr if m.group(3)=='0')
    G=[];cur=None
    for x in open('%s/%s.cov_hits.txt'%(d,n)):
        q=x.split()
        if len(q)<4: continue
        if cur!=q[1]: cur=q[1]; G.append([])
        G[-1].append(q[-1])
    hit=set()
    for k,m in enumerate(tr):
        if k>=len(G): break
        hit.update(G[k] if m.group(3)=='0' else G[k][:-1])
    tot={a.lower() for a in B[i]}; hit={a.lower() for a in hit}
    print(n,'trials',len(tr),'realDT',dt,'stock0',s0,'blocks %d/%d'%(len(hit&tot),len(tot)),'uncov',sorted(tot-hit)[:5])
