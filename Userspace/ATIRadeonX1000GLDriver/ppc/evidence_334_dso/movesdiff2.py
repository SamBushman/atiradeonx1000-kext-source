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
A=load(sys.argv[1]);B=load(sys.argv[2]);NA=nm(sys.argv[3]);NB=nm(sys.argv[4]);SHIFT=int(sys.argv[5],0)
tok=re.compile(r'0x[0-9a-f]+|[A-Za-z_][A-Za-z_0-9.$]*')
def vals(ops,N):
    out=[]
    for t in tok.findall(ops):
        if t.startswith('0x'): out.append(('n',int(t,16)))
        elif t in N: out.append(('s',N[t]))     # symbol operand: its address
    return out
def shape(ops): return tok.sub(lambda m:'#' if (m.group(0).startswith('0x') or m.group(0) in NA or m.group(0) in NB) else m.group(0),ops)
for name in sys.argv[6:]:
    a=A[name];b=B[name]; tot=len(a); diff=expl=0; unexpl=[]; hist={}
    for x,y in zip(a,b):
        px=x.split('\t');py=y.split('\t')
        if px[1:]==py[1:]: continue
        diff+=1
        ox=' '.join(px[1:]);oy=' '.join(py[1:])
        va=vals(ox,NA);vb=vals(oy,NB)
        ok= shape(ox)==shape(oy) and len(va)==len(vb)
        ds=[]
        if ok:
            for (ka,u),(kb,v) in zip(va,vb):
                # a symbol operand stands for a full address, a number may be the lo16/hi16 of one: compare modulo 16 bits when either side is a symbol
                if ka=='s' or kb=='s':
                    d=((v-u+0x8000)&0xffff)-0x8000 if (ka!=kb) else v-u
                    if ka!=kb: # numeric side holds lo16 of its own address, symbol side the full address
                        u2=u&0xffff if ka=='s' else u; v2=v&0xffff if kb=='s' else v
                        d=((v2-u2+0x8000)&0xffff)-0x8000
                else: d=v-u
                ds.append(d)
            ok=all(d in (0,SHIFT) for d in ds)
        if ok: expl+=1; hist[tuple(ds)]=hist.get(tuple(ds),0)+1
        else: unexpl.append((px[0],ox,oy,ds))
    print('%-32s lines %5d  differing %4d  explained by shift %+d: %4d  unexplained: %d'%(name,tot,diff,SHIFT,expl,len(unexpl)))
    for u in unexpl[:10]: print('   UNEXPLAINED',u)
