import re,sys,glob,os,collections,json
pat=re.compile(r'(AT|DT) (\S+)\s+trial (\d+) mode \d+: stock st=(\d+) r3=(\w+) dg=(\w+) \| rebuilt st=(\d+) r3=(\w+) dg=(\w+)')
R=collections.defaultdict(dict)
for f in glob.glob('d_*/out/*.out'):
    d=f.split('/')[0]; b=os.path.basename(f)[:-4]; n,m=b.rsplit('.',1)
    if m not in('real','sc','rot'): continue
    R[(d,n)][m]=[x for x in (pat.match(l) for l in open(f,errors='replace')) if x]
res={}
for (d,n),r in R.items():
    if set(r)!={'real','sc','rot'}: continue
    rl,sc,ro=r['real'],r['sc'],r['rot']
    rd=sum(x.group(1)=='DT' for x in rl); s0=sum(x.group(4)=='0' for x in rl); sd=sum(x.group(1)=='DT' for x in sc)
    rr=[x for x in ro if x.group(1)=='DT']; ob=sum(x.group(4)=='0' and x.group(7)=='0' for x in rr)
    ok=len(rl)>=50 and rd==0 and sd==0 and s0>=20 and len(rr)>=20 and ob>=20
    res[(d,n)]=(len(rl),rd,s0,sd,len(rr),ob,ok)
json.dump({'%s|%s'%k:v for k,v in res.items()},open('audit.json','w'))
print(len(res),'complete triples;',sum(v[6] for v in res.values()),'pass')
