import re,sys,glob,os,collections
d=sys.argv[1]
pat=re.compile(r'(AT|DT) (\S+)\s+trial (\d+) mode \d+: stock st=(\d+) r3=(\w+) dg=(\w+) \| rebuilt st=(\d+) r3=(\w+) dg=(\w+)')
rows=collections.defaultdict(dict)
for f in glob.glob(d+'/*.out'):
    b=os.path.basename(f)[:-4].split('.'); 
    if len(b)!=3: continue
    n,t,m=b
    T=[pat.match(l) for l in open(f,errors='replace')]; T=[x for x in T if x]
    rows[(n,t)][m]=T
print('#name\ttype\ttrials\trealDT\tstock0\tsameDT\trotDT\trotboth\tverdict')
for (n,t),r in sorted(rows.items()):
    if set(r)!={'real','sc','rot'}: print('%s\t%s\tincomplete'%(n,t)); continue
    rl,sc,ro=r['real'],r['sc'],r['rot']
    df=lambda x: x.group(1)=='DT' or x.group(4)!=x.group(7) or x.group(5)!=x.group(8) or x.group(6)!=x.group(9)
    rd=sum(df(x) for x in rl); s0=sum(x.group(4)=='10' for x in rl)
    sd=sum(df(x) for x in sc); od=sum(df(x) for x in ro)
    ob=sum(x.group(4)=='10' and x.group(7)=='10' for x in ro)
    ok=len(rl)>=100 and rd==0 and sd==0 and s0>=20 and od>=20 and ob>=20
    print('%s\t%s\t%d\t%d\t%d\t%d\t%d\t%d\t%s'%(n,t,len(rl),rd,s0,sd,od,ob,'PASS' if ok else 'fail'))
