import re,sys
def load(p):
    d=[]
    for l in open(p,errors='replace'):
        m=re.match(r'([0-9a-f]{8})\t(\S+)\t?(.*)',l)
        if m: d.append((int(m.group(1),16),m.group(2),m.group(3).split(';')[0].strip()))
    return d
src={'GLEngine':('/home/sam/g5logs/g181/stock_gleng.dis','ifd/ifd_gleng_new.dis','objmap/final_gleng.tsv'),'libGLProgrammability':('/home/sam/g5logs/final_eval/fnfuzz/stock_glprog.dis','ifd/ifd_glprog_new.dis','objmap/final_glprog.tsv'),'GLDriver':('/home/sam/g5logs/final_eval/fnfuzz/stock_gld.dis','ifd/ifd_gld_new.dis','objmap/final_gld.tsv')}
led={}
for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv'):
    p=l.split('\t')
    if len(p)>11:
        try: led[(p[0],p[1])]=(int(p[2],16),int(p[3]))
        except: pass
name,lost,corp=sys.argv[1],sys.argv[2],sys.argv[3]
S=load(src[corp][0]);H=load(src[corp][1]);fin={}
for l in open(src[corp][2]):
    p=l.split('\t')
    try: fin[p[0]]=(int(p[3],16),int(p[4]))
    except: pass
a,sz=led[(corp,name)]; h,he=fin[name]
nxt=[x for (c,n),(aa,ss) in led.items() if c==corp and aa>a for x in [aa]]; nxt=min(nxt) if nxt else a+sz
sz=min(sz,nxt-a)
print('== %s stock %x+%d (clamped to next row) h7 %x+%d'%(name,a,sz,h,he))
for K in [int(x,16) for x in lost.split(',') if x.startswith('0x')]:
    def hits(L,lo,n):
        r=[]
        for ad,m,o in L:
            if lo<=ad<lo+n:
                vals=set()
                for t in re.findall(r'-?0x[0-9a-f]+|\b\d+\b',o):
                    try: v=int(t,0)
                    except: continue
                    vals.add(v&0xffff)
                if (K in vals or K-1 in vals or K+1 in vals) and m.split('.')[0] in ('cmpwi','cmplwi','subfic','addi','addic','li','ori','andi','rlwinm','cmpi','xori','addis','mulli','srawi','slwi'): r.append('%x %s %s'%(ad,m,o))
        return r
    print(' K=%#x stock:'%K,hits(S,a,sz)[:6]); print('        h7:',hits(H,h,he)[:8])
