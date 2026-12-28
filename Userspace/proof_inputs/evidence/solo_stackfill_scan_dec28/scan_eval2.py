import re,sys,glob,collections,os
# scan_eval2.py DIR : glprog in-process STACKFILL scan v2 (fork H Dec 28). per shard sNN: side stock|head; same-fill legs F0/F5/Ff compared per (row,trial,mode) on st/r3/dg; cross-fill legs X05/X5f: ND lines (stock disagreed with itself across fills, covers typed i r3 and typed d f1) counted per row.
R=re.compile(r'^(?:AT|DT)\s+(\S+)\s+trial (\d+) mode (\d+): stock st=(\S+) r3=(\S+) dg=(\S+)')
N=re.compile(r'^ND\s+(\S+)\s+trial')
def ld(p):
    d={}
    if not os.path.exists(p): return None
    for l in open(p,errors='replace'):
        m=R.match(l)
        if m: d[(m.group(1),int(m.group(2)),int(m.group(3)))]=m.groups()[3:]
    return d
def nd(p):
    c=collections.Counter()
    if not os.path.exists(p): return None
    for l in open(p,errors='replace'):
        m=N.match(l)
        if m: c[m.group(1)]+=1
    return c
cov=collections.OrderedDict(); flag=collections.defaultdict(list); notrun=[]
for dd in sorted(glob.glob(sys.argv[1]+'/s*')):
    for side in ('stock','head'):
        legs={k:ld('%s/%s_%s.out'%(dd,side,k)) for k in ('F0','F5','Ff')}
        if any(v is None or not os.path.exists('%s/%s_%s.rc'%(dd,side,k)) for k,v in legs.items()): notrun.append((os.path.basename(dd),side)); continue
        rcs=[open('%s/%s_%s.rc'%(dd,side,k)).read().strip() for k in ('F0','F5','Ff','X05','X5f') if os.path.exists('%s/%s_%s.rc'%(dd,side,k))]
        a,b,c=legs['F0'],legs['F5'],legs['Ff']
        for k in a:
            r=k[0]; e=cov.setdefault((side,r),[0,0,0,0,0,os.path.basename(dd)]); e[0]+=1; e[1]+= a[k][0]=='0'
            for lg,o in (('F5',b),('Ff',c)):
                if k in o and o[k]!=a[k]: e[2]+=1; flag[(side,r)].append((lg,k[1],k[2],a[k],o[k]))
        keymis=len(set(a)^set(b))+len(set(a)^set(c))
        for lg in (() if os.path.exists(dd+'/noX') else ('X05','X5f')):
            cn=nd('%s/%s_%s.out'%(dd,side,lg))
            if cn is None: notrun.append((os.path.basename(dd),side+'_'+lg)); continue
            for r,n in cn.items():
                e=cov.setdefault((side,r),[0,0,0,0,0,os.path.basename(dd)]); e[3]+=n; flag[(side,r)].append((lg,'ND lines',n,'',''))
        print(os.path.basename(dd),side,'rc',rcs,'trial-lines F0',len(a),'F5',len(b),'Ff',len(c),'keymismatch',keymis)
print('rows scanned (side,row):',len(cov),'rows flagged:',len(flag),'not run:',notrun)
low=[(k,v) for k,v in cov.items() if v[1]<20]
print('rows with <20 stock-normal trials (low coverage):',len(low))
for k,v in sorted(flag.items()): print('FLAG',k[0],k[1],'legs',sorted({x[0] for x in v}),'example',v[0][1:3])
if len(sys.argv)>2:
    with open(sys.argv[2],'w') as f:
        f.write('side\trow\ttrials\tstock_normal\tfill_diff_trials\tND_lines\tshard\n')
        for (s,r),v in cov.items(): f.write('%s\t%s\t%d\t%d\t%d\t%d\t%s\n'%(s,r,v[0],v[1],v[2],v[3],v[5]))
