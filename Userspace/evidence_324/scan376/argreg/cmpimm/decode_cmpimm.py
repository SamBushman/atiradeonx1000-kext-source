import re,sys
def load(p):
    L=[]
    for l in open(p,errors='replace'):
        m=re.match(r'([0-9a-f]{8})\t(\S+)\t?(.*)',l)
        if m: L.append((int(m.group(1),16),m.group(2),m.group(3).split(';')[0].strip()))
    return L
led={}
for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv'):
    p=l.split('\t')
    if len(p)>11:
        try: led[(p[0],p[1])]=(int(p[2],16),int(p[3]),p[11].strip())
        except: pass
src={'GLEngine':('/home/sam/g5logs/g181/stock_gleng.dis','ifd/ifd_gleng_new.dis'),'libGLProgrammability':('/home/sam/g5logs/final_eval/fnfuzz/stock_glprog.dis','ifd/ifd_glprog_new.dis'),'GLDriver':('/home/sam/g5logs/final_eval/fnfuzz/stock_gld.dis','ifd/ifd_gld_new.dis')}
cache={}
def get(c):
    if c not in cache: cache[c]=(load(src[c][0]),load(src[c][1]))
    return cache[c]
def ext(L,a,sz): return [x for x in L if a<=x[0]<a+sz]
def hexs(c): 
    out=set()
    for x in c.split(','):
        if x.startswith('0x'): out.add(int(x,16))
    return out
name=sys.argv[1]; lost=hexs(sys.argv[2]); gained=hexs(sys.argv[3]); corp=sys.argv[4] if len(sys.argv)>4 else 'GLEngine'
k=(corp,name)
if k not in led: print('no ledger',k); sys.exit()
a,sz,h=led[k]; S,H=get(corp)
fin={'GLEngine':'objmap/final_gleng.tsv','libGLProgrammability':'objmap/final_glprog.tsv','GLDriver':'objmap/final_gld.tsv'}[corp]
hext=None
for l in open(fin):
    p=l.split('\t')
    if p[0]==name:
        try: h=p[3]; hext=int(p[4])
        except: pass
h=int(h,16) if h and h!='-' else None
se=ext(S,a,sz); he=ext(H,h,hext or sz) if h else []
def val(s):
    r=set()
    for m in re.finditer(r'(?<![0-9a-zA-Z_])(-?0x[0-9a-f]+|\d+)(?![0-9a-z_])',s):
        try: v=int(m.group(1),0)
        except: continue
        r.add(v&0xffffffff); r.add(v&0xffff)
        if v<0: r.add((-v)&0xffff)
    return r
print('==',name,hex(a),sz,'h7',hex(h) if h else None,'lost',[hex(x) for x in lost],'gained',[hex(x) for x in gained])
near=lambda S_:{x+d for x in S_ for d in (-2,-1,0,1,2)}
for tag,E,want in (('STOCK',se,near(gained)|lost),('H7',he,near(lost)|gained)):
    for i,(ad,m,o) in enumerate(E):
        if m in('cmpwi','cmplwi','cmpw','cmplw','addi','subfic','andi.','ori','li','cmpi','addis','andis.','oris','ori','xori','rlwinm') or True:
            v=val(o)
            if (v&want) and m.startswith(('cmp','subfic','addi','andi','ori','li','xori')):
                ctx=' ; '.join('%s %s'%(x[1],x[2]) for x in E[max(0,i-1):i+4])
                print(' ',tag,hex(ad),m,o,'|',ctx[:160])
