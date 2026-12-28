import csv,re,os,collections
P='proof_inputs/'
H=os.path.expanduser('~/g5logs/proof_ledger/h7/retdef/')
exp=[l.rstrip('\n').split('\t') for l in open(H+'newly_exposed_credited_rows.tsv') if not l.startswith('#')]
EX={(e[1],e[2]):e for e in exp}
bytype=collections.defaultdict(dict)   # (corpus,name)-> {run:type}
def rd(path):
    return [l.rstrip('\n').split('\t') for l in open(path) if l.strip() and not l.startswith('#')]
for r in rd(P+'runs.tsv'):
    run,cor,led,first,count=r[0],r[1],r[2],int(r[3]),int(r[4])
    try: L=[x for x in rd(P+'runs/'+led) if len(x)>1]
    except OSError: continue
    sl=L[first:first+count] if count>0 else L[first:]
    for x in sl:
        if (cor,x[1]) in EX: bytype[(cor,x[1])][run]=x[-1]
pt=collections.defaultdict(set)
for l in open(P+'gleng_per_trial_credit.tsv'):
    f=l.rstrip('\n').split('\t')
    if len(f)>=3 and f[0]=='GLEngine':
        for m in re.findall(r'\((\S+?) on head',f[2]): pt[(f[0],f[1])].add(m)
# per-trial runs: ledger in runs/<run>/*ledger.tsv
def pert(run,cor,name):
    d=P+'runs/'+run
    if not os.path.isdir(d): return None
    for fn in os.listdir(d):
        if fn.endswith('ledger.tsv'):
            for x in rd(d+'/'+fn):
                if len(x)>1 and x[1]==name: return x[-1]
    return None
out=[]; C=collections.Counter()
for k,e in EX.items():
    pr={}
    for run in pt.get(k,()):
        t=pert(run,k[0],k[1])
        if t: pr[run]=t
    allr=dict(bytype.get(k,{})); 
    types=set(pr.values())|set(allr.values())
    ptt=set(pr.values())
    if not types: cl='NO-RUN-RESOLVED'
    elif types<= {'v','-'}: cl='ONLY-v/-'
    elif ptt and ptt<= {'v','-'}: cl='per-trial credit typed v/- (other runs typed i/d)'
    else: cl='has i/d typed run'
    C[(k[0],cl)]+=1; out.append((k[0],k[1],e[0],e[7],cl,','.join(sorted(types)),','.join(sorted(ptt))))
for k,n in sorted(C.items()): print(n,k)
open(H+'exposed_row_types2.tsv','w').write('\n'.join('\t'.join(o) for o in out)+'\n')
