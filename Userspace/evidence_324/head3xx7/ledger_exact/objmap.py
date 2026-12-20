import sys,re,collections,bisect
sys.path.insert(0,'/home/sam/g5logs/g181/h7')
import disp_resolve as D
def load(objnm,imgnm,szf=None):
    syms=collections.defaultdict(list)
    for l in open(objnm):
        m=re.match(r'(\S+)\s+([0-9a-f]{8})? ?\s*([A-Za-z]) (\S+)$',l.rstrip())
        p=l.split()
        if len(p)==4 and p[2] in 'Tt': syms[p[0]].append((int(p[1],16),p[3]))
    img={x[1]:x[0] for x in D.load_nm(imgnm) if x[2] in 'tT'}
    out={};stats=collections.Counter()
    for o,L in syms.items():
        L.sort()
        bases=collections.Counter(img[n]-off for off,n in L if n in img)
        if not bases: stats['no-anchor']+=1;continue
        b,c=bases.most_common(1)[0]
        stats['consistent' if len(bases)==1 else 'inconsistent']+=1
        out[o]=(b,L,len(bases))
    if szf:
        sz={}
        for l in open(szf):
            p=l.split()
            sz[p[0]]=(int(p[1],16),int(p[2].split('^')[1]))
        order=sorted(sz)
        # include objects with no text symbols too, to chain bases
        prev=None;bad=0;fill=0
        for o in order:
            size,al=sz[o]
            if size==0: continue
            if prev is not None:
                pb,ps=prev
                pred=((pb+ps)+(1<<al)-1)//(1<<al)*(1<<al)
                if o in out and out[o][2]==1:
                    if out[o][0]!=pred: bad+=1
                elif o in syms and syms[o]:
                    out[o]=(pred,syms[o],0);fill+=1
                    stats['chain-filled']+=1
            if o in out: prev=(out[o][0],size)
            elif prev is not None: prev=(pred,size)
        stats['chain-mismatch']=bad
    return out,stats
if __name__=='__main__':
    for tag,nm,img in(('old','objmap/objnm_gld_r383d.txt','dp/nm_gld_old.txt'),('new','objmap/objnm_gld_78b9ceda.txt','dp/nm_gld_new.txt')):
        o,s=load(nm,img);print(tag,len(o),dict(s))
