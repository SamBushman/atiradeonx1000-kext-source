import re,sys
man=[l.rstrip('\n').split('\t') for l in open('/home/sam/g5logs/g181/arith/manifest.tsv') if not l.startswith('#')]
def parse(p):
    d={};cur=None
    for l in open(p,errors='replace'):
        l=l.strip()
        if l.startswith('## '): cur=l[3:]; d[cur]=None
        elif cur and l.startswith('render'):
            m=re.search(r'min (\d+) (\d+) (\d+) (\d+) max (\d+) (\d+) (\d+) (\d+) center (\w+)',l)
            mn=tuple(map(int,m.groups()[:4])); mx=tuple(map(int,m.groups()[4:8])); d[cur]=(mn,mx,tuple(int(m.group(9)[i:i+2],16) for i in (0,2,4,6)))
        elif cur and l.startswith('skip') and d[cur] is None: d[cur]='skip'
    return d
S=parse(sys.argv[1]); H=parse(sys.argv[2])
print('case tol expected | stock center maxerr | head center maxerr | stock==head')
bad=[]
for r in man:
    f=r[0].split('/')[-1]; exp=tuple(int(x) for x in r[3].split(',')); tol=int(r[4])
    def e(v):
        if v is None or v=='skip': return v,None
        c=v[2]; return c,max(abs(a-b) for a,b in zip(c,exp))
    sc,se=e(S.get(f)); hc,he=e(H.get(f))
    same = (S.get(f)==H.get(f))
    flag=''
    if se is not None and se>tol: flag+=' STOCK>tol'
    if he is not None and he>tol: flag+=' HEAD>tol'
    if not same: flag+=' DIFF'
    print(f,tol,exp,'|',sc,se,'|',hc,he,'|',same,flag)
