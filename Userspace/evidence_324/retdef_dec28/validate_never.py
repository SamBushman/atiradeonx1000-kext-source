import re,glob,sys,collections
V={}
for l in open('retdef_all.tsv'):
    q=l.rstrip('\n').split('\t')
    if l.startswith('#'): continue
    V[q[1]]=q[4]          # name -> r3 verdict (names may collide across corpora; only GLEngine/GLDriver runs used)
pat=re.compile(r'^(AT|DT) (\S+)\s+trial (\d+) mode (\d+): stock st=(\d+) r3=(\w+)(?: f1=\w+)? dg=\w+ \| rebuilt .*? \| args (\w+)')
tot=collections.Counter(); bad=collections.defaultdict(list)
for f in glob.glob('/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/runs/*/head.out.txt'):
    for l in open(f,errors='replace'):
        m=pat.match(l)
        if not m: continue
        n=m.group(2); v=V.get(n)
        if v is None or m.group(5)!='0': continue
        tot[v]+=1
        if v=='never' and m.group(6)!=m.group(7): bad[n].append((f.split('/')[-2],m.group(3),m.group(6),m.group(7)))
print('trials by verdict',dict(tot)); print('never-verdict functions with stock r3 != arg0:',len(bad))
for n,b in list(bad.items())[:20]: print(n,len(b),b[0])
print('--- refined: never functions whose stock r3 is neither always == args[0] nor a single constant per run')
R=collections.defaultdict(lambda: collections.defaultdict(list))
for f in glob.glob('/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/runs/*/head.out.txt'):
    run=f.split('/')[-2]
    for l in open(f,errors='replace'):
        m=pat.match(l)
        if not m or m.group(5)!='0': continue
        n=m.group(2)
        if V.get(n)=='never': R[n][run].append((m.group(6),m.group(7)))
sus=[]
for n,runs in R.items():
    for run,t in runs.items():
        eq=all(a==b for a,b in t); const=len({a for a,b in t})==1
        if not eq and not const: sus.append((n,run,len(t),len({a for a,b in t})))
print(len(R),'never-functions with runs;',len(sus),'suspect (function,run) pairs'); 
for s in sus[:25]: print(s)
