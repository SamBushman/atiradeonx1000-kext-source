import re,sys,glob,collections,os
R=re.compile(r'^(?:AT|DT)\s+(\S+)\s+trial (\d+) mode (\d+): stock st=(\S+) r3=(\S+) dg=(\S+) \| rebuilt st=(\S+) r3=(\S+) dg=(\S+)')
def ld(p):
    d={}
    for l in open(p,errors='replace'):
        m=R.match(l)
        if m: d[(m.group(1),int(m.group(2)))]=m.groups()[3:]
    return d
ND=collections.Counter(); NDS=0
flag=collections.defaultdict(lambda:[0,0,0,0,set()]); allrows=collections.defaultdict(int)
for dd in sorted(glob.glob(sys.argv[1]+'/s*')):
    if not os.path.exists(dd+'/F0.out'):
        print(os.path.basename(dd),'NOT RUN',[x for x in ('SKIP','INVALID') if os.path.exists(dd+'/'+x)]); continue
    a=ld(dd+'/F0.out'); b=ld(dd+'/F5.out')
    for fn in ('F0','F5'):
        for l in open(dd+'/'+fn+'.out',errors='replace'):
            if l.startswith('ND '): ND[l.split()[1]]+=1
            m=re.search(r', (\d+) nondeterministic in the stock',l)
            if m: NDS+=int(m.group(1))
    miss=len(set(a)^set(b))
    for k in set(a)|set(b):
        r=k[0]; allrows[r]+=1
    for k in a:
        if k in b:
            r=k[0]; x=a[k][:3]; y=b[k][:3]
            if x!=y:
                f=flag[r]; f[0]+=1
                if x[0]!=y[0]: f[1]+=1
                if x[1]!=y[1]: f[2]+=1
                if x[2]!=y[2]: f[3]+=1
                f[4].add(os.path.basename(dd))
    print(os.path.basename(dd),open(dd+'/info.txt').read().split()[1:2],'trials F0',len(a),'F5',len(b),'keymismatch',miss)
print('ND lines per row (stock disagreed with itself):',dict(ND),'summary nondeterministic count',NDS)
print('rows scanned',len(allrows),'rows flagged',len(flag))
for r,f in sorted(flag.items()): print('FLAG',r,'diff-trials',f[0],'st',f[1],'r3',f[2],'dg',f[3],sorted(f[4]))
