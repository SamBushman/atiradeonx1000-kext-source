import re,sys
rows=[l.rstrip('\n').split('\t') for l in open('/home/sam/g5logs/g181/arith2/manifest.tsv') if not l.startswith('#')]
def parse(p):
    d={};cur=None
    for l in open(p,errors='replace'):
        l=l.strip()
        m=re.match(r'## (\d+) ',l)
        if m: cur=int(m.group(1)); d[cur]=None; continue
        if cur is None: continue
        if l.startswith('render'):
            m=re.search(r'center (\w{8})',l); c=m.group(1); d[cur]=tuple(int(c[i:i+2],16) for i in (0,2,4,6))
        elif l.startswith('skip') and d[cur] is None: d[cur]='skip'
    return d
S=parse(sys.argv[1]);H=parse(sys.argv[2])
nS=nH=nD=nB=0
print('i file pixel kind tol exp | stock err | head err | same')
for i,r in enumerate(rows):
    f=r[0].split('/')[-1]; exp=tuple(int(x) for x in r[3].split(',')); tol=int(r[4]); kind=r[9]
    def e(v):
        if v is None: return 'norender',None
        if v=='skip': return 'skip',None
        return v,max(abs(a-b) for a,b in zip(v,exp))
    sv,se=e(S.get(i)); hv,he=e(H.get(i)); flag=''
    if kind=='value':
        if se is None or se>tol: flag+=' STOCK-OFF'
        if he is None or he>tol: flag+=' HEAD-OFF'
    if S.get(i)!=H.get(i): flag+=' DIFF'
    print(i,f,r[6],kind,tol,exp,'|',sv,se,'|',hv,he,'|',flag)
