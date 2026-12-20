import re,collections,sys
pat=re.compile(r'^(AT|DT) (\S+)\s+trial (\d+) mode (\d+).*?: stock st=(\d+) r3=(\w+) dg=(\w+) \| rebuilt st=(\d+) r3=(\w+) dg=(\w+) \| args (.*?)(?: \||$)')
def load(p):
    d={}
    for l in open(p):
        m=pat.match(l)
        if m: d[(m[2],int(m[3]),int(m[4]))]=m.groups()
    return d
n=load(sys.argv[1]); e=load(sys.argv[2])
ret={}
for l in open(sys.argv[3]):
    p=l.rstrip('\n').split('\t')
    if len(p)>=7: ret[p[1]]=p[6]
z=lambda s:'ok' if s=='0' else ('exit' if s in('9','99') else 'fault')
c=collections.Counter(); rows=collections.defaultdict(collections.Counter)
common=set(n)&set(e)
for k in common:
    a,b=n[k],e[k]; r=k[0]; cls=[]
    if a[0]!=b[0]: cls.append('ATDT')
    if z(a[4])!=z(b[4]): cls.append('stock:%s/%s'%(z(a[4]),z(b[4])))
    if z(a[7])!=z(b[7]): cls.append('reb:%s/%s'%(z(a[7]),z(b[7])))
    if a[4]=='0' and b[4]=='0' and ret.get(r)=='i' and a[5]!=b[5]: cls.append('r3')
    key='+'.join(cls) or 'agree'; c[key]+=1; rows[key][r]+=1
print('native',len(n),'emu',len(e),'common',len(common))
for k,v in c.most_common(12): print(k,v, rows[k].most_common(3) if k!='agree' else '')
print('native DT',sum(1 for k in n if n[k][0]=='DT'),'emu DT',sum(1 for k in e if e[k][0]=='DT'))
