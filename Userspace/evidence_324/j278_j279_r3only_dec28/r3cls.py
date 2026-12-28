import re,sys,collections
pat=re.compile(r'^AT (\S+)\s+trial (\d+) mode (\d+): stock st=(\d+) r3=(\w+) dg=(\w+) \| rebuilt st=(\d+) r3=(\w+) dg=(\w+)')
R=collections.defaultdict(lambda:[0,0,0,0,0])   # trials, diff, r3only, other
for l in open(sys.argv[1],errors='replace'):
    m=pat.match(l)
    if not m: continue
    n,t,md,s1,r1,d1,s2,r2,d2=m.groups()
    if md!='0': continue
    x=R[n]; x[0]+=1
    if (s1,r1,d1)!=(s2,r2,d2):
        x[1]+=1
        if s1==s2 and d1==d2 and r1!=r2: x[2]+=1
        else: x[3]+=1
for n,x in sorted(R.items()):
    if x[1]: print(n,'trials',x[0],'diff',x[1],'r3only',x[2],'other',x[3])
