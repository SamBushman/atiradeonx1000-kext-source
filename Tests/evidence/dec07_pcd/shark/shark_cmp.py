import re,sys,bisect,collections
L='/home/sam/atiradeonx1000-kext-source/Userspace/ATIRadeonX1000GLDriver/ppc/ledger.tsv'
fm={}
for l in open('funcmap_gld.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>=2: fm[p[1]]=p[0]
rows=[]
for l in open(L):
    p=l.split('\t')
    try: rows.append((int(p[0],16),int(p[1]),p[2]))
    except: pass
rows.sort(); starts=[r[0] for r in rows]
def stockname(a):
    o=a-0x1146000; i=bisect.bisect_right(starts,o)-1
    if i<0: return None
    s,n,nm=rows[i]; 
    if o>=s+n: return None
    old=nm.lstrip('_'); return fm.get(old,fm.get(nm,old))
def parse(f,us,stock):
    d=collections.OrderedDict(); lib=collections.Counter()
    for l in open(f):
        tk=l.split()
        if len(tk)<5 or not tk[0].endswith('%'): continue
        try: pct=float(tk[0][:-1]); a=int(tk[-2],16); int(tk[-1],16)
        except ValueError: continue
        libn=tk[-3]; sym=' '.join(tk[1:-3])
        if libn=='[unreadable]' or not libn: libn='unreadable'
        t=pct/100*us
        k='GLDriver' if 'GLDriver' in libn else ('GLEngine' if 'GLEngine' in libn else libn)
        lib[k]+=t
        name=sym
        if stock and 'GLDriver' in libn:
            nm=stockname(a)
            name=nm if nm and sym.startswith('0x') else sym+'(lump)'
        if 'GLDriver' in libn or 'GLEngine' in libn:
            d[name]=d.get(name,0)+t
    return d,lib
def us(f,test):
    for l in open(f):
        if test in l: return float(re.search(r'median ([\d.]+)',l).group(1))
for tag,test in (('light','lighting move light'),('mat','matrix change + draw')):
    u_s=us('pcd_%s_S.txt'%tag,test); u_r=us('pcd_%s_R.txt'%tag,test)
    ds,ls=parse('pcd_%s_S_001-report.txt'%tag,u_s,True); dr,lr=parse('pcd_%s_R_001-report.txt'%tag,u_r,False)
    print('==== %s: stock %.3f us/draw, rebuilt %.3f (%+.1f%%)'%(test,u_s,u_r,(u_r/u_s-1)*100))
    for k in sorted(set(ls)|set(lr)): print('  lib %-34s stock %.3f rebuilt %.3f us/draw (%+.3f)'%(k,ls[k],lr[k],lr[k]-ls[k]))
    names=sorted(set(ds)|set(dr),key=lambda n:-abs(dr.get(n,0)-ds.get(n,0)))
    print('  top per-function deltas (us/draw): stock rebuilt delta')
    for n in names[:14]: print('   %-42s %.3f %.3f %+.3f'%(n[:42],ds.get(n,0),dr.get(n,0),dr.get(n,0)-ds.get(n,0)))
