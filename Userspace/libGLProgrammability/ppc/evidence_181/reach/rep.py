import pickle,sys,bisect
d=pickle.load(open('reach.pkl','rb')); names=d['names']
cov={}
for l in open('../cov_final.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[0].startswith('0x'): cov[int(p[0],16)]=p[3]
rows=[l.rstrip('\n').split('\t') for l in open('../unreached_final.tsv')][1:]
dataref=d['dataref']
def nm(a): return names.get(a,hex(a)).replace('__','::')[:48]
out=[]
for r in rows:
    a=int(r[0],16)
    if r[3].startswith('tiny') or r[3]=='static blocker': continue
    cs=sorted(d['call'].get(a,[])); ca=sorted(d['codeaddr'].get(a,[])); dr=dataref.get(a,[])
    ex=a in d['exports']
    print('%s %s size=%s export=%s callers=%s codeaddr=%s data=%s'%(hex(a),r[1][:40],r[2],ex,[nm(c)+('[Y]' if cov.get(c)=='yes' else '[n]') for c in cs],[nm(c) for c in ca],dr))
