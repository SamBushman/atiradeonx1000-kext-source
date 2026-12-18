import re,sys,bisect
from screen import load,ZERO
LD=('lwz','lbz','lhz','lha','lfs','lfd','lwzu','lbzu','lhzu','lmw','stw','stb','sth','stfs','stfd','stwu','stmw','stbu','sthu')
def cnt(D,A,a,end):
    i=bisect.bisect_left(A,a); j=bisect.bisect_left(A,end); ins=[D[x] for x in A[i:j]]
    der=set(); n=0
    for k,(op,args) in enumerate(ins):
        p=[x.strip() for x in args.split(',')]
        if op in('cmpwi','cmplwi') and p[-1] in ZERO and p[-2] in der and any(y[0].startswith(('beq','bne','bgt','blt','ble','bge')) for y in ins[k+1:k+25]): n+=1
        if op in('or.','mr.') and len(p)>1 and p[1] in der: n+=1
        m=re.match(r'^(?:0x[0-9a-f]+|-?\d+|[A-Za-z_][\w.@+-]*)\((r\d+)\)$',p[-1]) if p else None
        if m and op in LD and m.group(1)!='r1': der.add(m.group(1))
        isdef = p and not op.startswith(('st','b','cmp','mtspr','nop'))
        if isdef: der.discard(p[0]) if not (m and m.group(1)==p[0] and False) else None
        if isdef and m and m.group(1)!='r1' and m.group(1)!=p[0]: der.add(m.group(1))
        if op in('bl','bla','bctrl'): 
            for r in ('r0','r2','r3','r4','r5','r6','r7','r8','r9','r10','r11','r12'): der.discard(r)
    return n
def run(sdis,hdis,ndis,led):
    S,_=load(sdis); sa=sorted(S); D={}
    for tag,p in (('h',hdis),('n',ndis)):
        d,lab=load(p); D[tag]=(d,sorted(d),lab,sorted(set(v for v in lab.values() if v)))
    out=[]
    for l in open(led):
        r=l.rstrip('\n').split('\t')
        try: a=int(r[0],16); sz=int(r[1]); n=r[2]
        except: continue
        if sz<12: continue
        res=[cnt(S,sa,a,a+sz)]
        for tag in 'hn':
            d,A,lab,st=D[tag]; h=lab.get(n) or lab.get('_'+n)
            if not h: res.append(None); continue
            k=bisect.bisect_right(st,h); end=st[k] if k<len(st) else h+sz
            res.append(cnt(d,A,h,end))
        out.append((n,a,res))
    return out
if __name__=='__main__':
    rows=run(*sys.argv[1:5]); R=[r for r in rows if r[2][1] is not None and r[2][2] is not None]
    st=sum(r[2][0] for r in R); h=sum(r[2][1] for r in R); nn=sum(r[2][2] for r in R)
    hl=[r for r in R if r[2][1]<r[2][0]]; nl=[r for r in R if r[2][2]<r[2][0]]
    print('paired',len(R),'post-deref tests stock/head/nn',st,h,nn,'| functions head<stock',len(hl),'nn<stock',len(nl),'restored',sum(1 for r in hl if r[2][2]>=r[2][0]))
    open('screen3_nl.txt','w').write('\n'.join('%s\t%x\t%s'%(r[0],r[1],r[2]) for r in nl))
    for r in nl[:25]: print(' ',r[0],hex(r[1]),r[2])
