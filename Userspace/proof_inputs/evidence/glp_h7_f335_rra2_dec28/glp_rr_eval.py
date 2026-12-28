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
    # gate rules identical to gle_eval.py: DT = the harness's own DT tag (it applies the ledger return typing); status 0 = completed without signal (fnfuzz_cov.c:1048 out->status = WTERMSIG when signalled; 10=SIGBUS 11=SIGSEGV 31=guard); stock-normal = stock st==0; rot both-normal = DT lines with stock st==0 and rebuilt st==0
    rd=sum(1 for x in rl if x.group(1)=='DT'); s0=sum(1 for x in rl if x.group(4)=='0')
    sd=sum(1 for x in sc if x.group(1)=='DT'); rr=[x for x in ro if x.group(1)=='DT']; od=len(rr)
    ob=sum(1 for x in rr if x.group(4)=='0' and x.group(7)=='0')
    ok=len(rl)>=50 and rd==0 and sd==0 and s0>=20 and od>=20 and ob>=20
    print('%s\t%s\t%d\t%d\t%d\t%d\t%d\t%d\t%s'%(n,t,len(rl),rd,s0,sd,od,ob,'PASS' if ok else 'fail'))
