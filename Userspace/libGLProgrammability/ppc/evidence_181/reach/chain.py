import pickle,collections,sys
d=pickle.load(open('reach.pkl','rb')); names=d['names']
cov={}
for l in open('../cov_final.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[0].startswith('0x'): cov[int(p[0],16)]=p[3]
pred=collections.defaultdict(set)
for t,cs in list(d['call'].items())+list(d['codeaddr'].items()):
    for c in cs: pred[t].add(c)
dr=d['dataref']
def nm(a): return names.get(a,hex(a))[:44]
def tag(a): return nm(a)+('{E}' if a in d['exports'] else '')+('[Y]' if cov.get(a)=='yes' else '[n]')+('<data>' if a in dr else '')
def up(a,depth,seen,ind):
    for p in sorted(pred[a],key=lambda x:names.get(x,'')):
        print(ind+tag(p)+(' (called by %d)'%len(pred[p])))
        if cov.get(p)!='yes' and p not in seen and depth>0:
            seen.add(p); up(p,depth-1,seen,ind+'   ')
for n in sys.argv[1:]:
    a=[k for k,v in names.items() if v==n or v.startswith(n)][0]
    print('==',tag(a)); up(a,4,{a},'  ')
