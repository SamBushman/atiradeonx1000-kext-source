import re,collections
W='/home/sam/g5logs/proof_ledger/wt/Userspace/'
rows=[l.rstrip('\n').split('\t') for l in open(W+'PROOF_LEDGER.tsv') if not l.startswith('#')]
CL={'PROVEN-STATIC','PROVEN-SEMANTIC','VERIFIED-DIFFERENTIAL','DOCUMENTED-DEVIATION','INTEGRATION-COVERED'}
gl={r[1]:r for r in rows if r[0]=='GLEngine'}
target=[n for n,r in gl.items() if r[5] in CL and 'ea5fcb98' in r[14] and '3b8fd502' not in r[14]]
other=[n for n,r in gl.items() if r[5] in CL and n not in target]
print('closed-on-old-head-only targets',len(target),' other closed',len(other))
notc=collections.defaultdict(set)
for l in open('not_closed.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>=3: notc[p[0]].add(p[2])
def load(tag,blocks,excl):
    inf={}  # id -> name
    for l in open(f'{tag}_informative.tsv'):
        if l.startswith('#'): continue
        f=l.split('\t'); inf[f[0]]=f[1]
    B={}
    for l in open(blocks):
        p=l.split()
        if len(p)>=2: B[p[0]]=set(p[1].split(','))
    # covout hits (raw) per id
    hit=collections.defaultdict(set); ntr=collections.defaultdict(set)
    for x in open(f'{tag}_covout.txt'):
        p=x.split()
        if len(p)<4: continue
        hit[p[0]].add(p[-1]); ntr[p[0]].add(p[1])
    # controls per name
    def dts(fn):
        c=collections.Counter(); a=collections.Counter()
        for l in open(fn,errors='replace'):
            if l.startswith('DIFF'): c[l.split()[1]]+=1
        return c
    rot=dts(f'{tag}_rot.out'); same=dts(f'{tag}_same.out')
    return inf,B,hit,rot,same
res={}
for tag,blk in (('plain27','gl_blocks.tsv'),('ctx30','gl_blocks_ctx30.tsv')):
    inf,B,hit,rot,same=load(tag,blk,None)
    d={}
    for i,n in inf.items():
        tot=B.get(i,set()); h=hit.get(i,set())
        d[n]=dict(id=i,blocks=len(tot),hit=len(tot&h),full=bool(tot) and tot<=h,rot=rot.get(n,0),same=same.get(n,0))
    res[tag]=d
    print(tag,'informative rows',len(inf),'rot differ>0',sum(1 for v in d.values() if v['rot']>0),'same differ>0',sum(1 for v in d.values() if v['same']>0),'full cov',sum(1 for v in d.values() if v['full']))
cat=collections.Counter(); cred={}
for n in target:
    why=[]
    ok=[]
    for tag in ('plain27','ctx30'):
        v=res[tag].get(n)
        if v is None: why.append(f'{tag}:not-in-controlled-rows'); continue
        if n in notc.get(tag,()): why.append(f'{tag}:in-not-closed-list'); continue
        if v['same']>0: why.append(f'{tag}:same-copy-differs'); continue
        if v['rot']==0: why.append(f'{tag}:rot-not-discriminating'); continue
        ok.append((tag,v))
    if not ok: cat['not credited: '+(' / '.join(sorted(set(w.split(':')[1] for w in why))) or 'no run')]+=1; continue
    # coverage: plain27 full, or union (needs same blocks) -> approximate: any run full
    full=[t for t,v in ok if v['full']]
    if full: cat['credited by '+'+'.join(full)]+=1; cred[n]=full
    else: cat['not credited: coverage incomplete in all qualifying runs ('+'/'.join(t for t,_ in ok)+')']+=1
for k,v in sorted(cat.items(),key=lambda x:-x[1]): print(v,k)
import json; json.dump(cred,open('cred.json','w'))
