import re,sys,bisect,collections
def load(p):
    d={};lab={};cur=None
    for l in open(p,errors='replace'):
        m=re.match(r'^([0-9a-f]{8,16})\t(\S+)\t?(.*)$',l.rstrip('\n'))
        if m:
            a=int(m.group(1),16); d[a]=(m.group(2),m.group(3))
            if cur and lab.get(cur,1) is None: lab[cur]=a
        else:
            m=re.match(r'^(\S+):$',l.strip())
            if m: cur=m.group(1); lab.setdefault(cur,None)
    return d,lab
ZERO=('0x0','0','__mh_bundle_header','__mh_dylib_header','__mh_execute_header')
CB=('beq','bne','bgt','blt','ble','bge')
def count(D,A,a,end):
    i=bisect.bisect_left(A,a); j=bisect.bisect_left(A,end); ins=[D[x] for x in A[i:j]]; n=0
    for k,(op,args) in enumerate(ins):
        p=[x.strip() for x in args.split(',')]
        t=False
        if op in('cmpwi','cmplwi') and p[-1] in ZERO: t=True
        elif op in('or.','mr.'): t=True
        if t and any(y[0].startswith(CB) for y in ins[k+1:k+25]): n+=1
    return n
def run(sdis,ldis,hdis,ndis,led):
    S,_=load(sdis); sa=sorted(S)
    D={}
    for tag,p in (('h',hdis),('n',ndis)):
        d,lab=load(p); A=sorted(d); starts=sorted(set(v for v in lab.values() if v)); D[tag]=(d,A,lab,starts)
    rows=[]
    for l in open(led):
        r=l.rstrip('\n').split('\t')
        try: a=int(r[0],16); sz=int(r[1]); n=r[2]
        except: continue
        if sz<12: continue
        cs=count(S,sa,a,a+sz); res=[cs]
        ok=True
        for tag in 'hn':
            d,A,lab,starts=D[tag]
            h=lab.get(n) or lab.get('_'+n)
            if not h: ok=False; res.append(None); continue
            k=bisect.bisect_right(starts,h); end=starts[k] if k<len(starts) else h+sz
            res.append(count(d,A,h,end))
        rows.append((n,a,sz,res))
    return rows
if __name__=='__main__':
    rows=run(*sys.argv[1:6])
    hl=[r for r in rows if r[3][1] is not None and r[3][1]<r[3][0]]
    nl=[r for r in rows if r[3][2] is not None and r[3][2]<r[3][0]]
    both=[r for r in hl if r[3][2] is not None and r[3][2]>=r[3][0]]
    nm=sum(1 for r in rows if r[3][1] is None or r[3][2] is None)
    print('functions',len(rows),'unpaired',nm,'head<stock',len(hl),'nn<stock',len(nl),'restored by flag (ctl<stock and nn>=stock)',len(both))
    open('screen_nl.txt','w').write('\n'.join('%s\t%x\tstock=%d ctl=%s nn=%s'%(r[0],r[1],*r[3][0:1],r[3][1],r[3][2]) for r in nl))
    for r in nl[:60]: print(r[0],hex(r[1]),r[3])
