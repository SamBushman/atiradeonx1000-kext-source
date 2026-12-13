import re,sys
def load(p):
    fn={};cur=None
    for l in open(p):
        l=l.rstrip('\n')
        if l.endswith(':') and not l.startswith('0'): cur=l[:-1]; fn[cur]=[]
        elif cur and '\t' in l: fn[cur].append(l)
    return fn
def nm(p):
    d={}
    for l in open(p):
        q=l.split()
        if len(q)==3 and re.match(r'[0-9a-f]{8}$',q[0]): d.setdefault(q[2],int(q[0],16))
    return d
A=load(sys.argv[1]);B=load(sys.argv[2]);NA=nm(sys.argv[3]);NB=nm(sys.argv[4]);OK=set(int(x,0) for x in sys.argv[5].split(','));SKIP=set(sys.argv[6].split(','))
tok=re.compile(r'0x[0-9a-f]+|[A-Za-z_][A-Za-z_0-9.$]*')
def vals(ops,N):
    o=[]
    for t in tok.findall(ops):
        if t.startswith('0x'): o.append(('n',int(t,16)))
        elif t in N: o.append(('s',N[t]))
    return o
def shape(ops): return tok.sub(lambda m:'#' if (m.group(0).startswith('0x') or m.group(0) in NA or m.group(0) in NB) else m.group(0),ops)
tf=df=0; tl=dl=ex=hi=un=0; unl=[]; funcs_diff=0; only=set(A)^set(B)
for n in A:
    if n in SKIP or n not in B: continue
    a,b=A[n],B[n]
    if len(a)!=len(b): print('LENGTH DIFF',n); continue
    tf+=1; fd=0
    for x,y in zip(a,b):
        tl+=1
        px=x.split('\t')[1:];py=y.split('\t')[1:]
        if px==py: continue
        dl+=1; fd=1
        ox=' '.join(px);oy=' '.join(py)
        va=vals(ox,NA);vb=vals(oy,NB); good=shape(ox)==shape(oy) and len(va)==len(vb)
        if good:
            for (ka,u),(kb,v) in zip(va,vb):
                if ka!=kb: u=u&0xffff if ka=='s' else u; v=v&0xffff if kb=='s' else v; d=((v-u+0x8000)&0xffff)-0x8000
                else: d=v-u
                if d not in OK and not (px[0]=='lis' and d in (-1,0,1)): good=False
        if good: ex+=1
        else: un+=1; unl.append((n,x,y))
    funcs_diff+=fd
print('functions compared %d (those with any raw line difference: %d), lines %d, differing lines %d, explained by the constant shift %d, unexplained %d; functions only in one image: %s'%(tf,funcs_diff,tl,dl,ex,un,sorted(only)))
for u in unl[:15]: print('  UNEXPLAINED',u)
