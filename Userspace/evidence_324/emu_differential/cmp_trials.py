import sys,re,collections
pat=re.compile(r'^(AT|DT) (\S+)\s+trial (\d+) mode (\d+): stock st=(\d+) r3=(\w+) dg=(\w+) \| rebuilt st=(\d+) r3=(\w+) dg=(\w+) \| args (.*?)(?: \||$)')
def load(p):
    d={}
    for l in open(p):
        m=pat.match(l)
        if m: d[(m[2],int(m[3]),int(m[4]))]=m.groups()
    return d
n=load(sys.argv[1]); e=load(sys.argv[2])
keys=set(n)&set(e); print('native',len(n),'emu',len(e),'common',len(keys))
c=collections.Counter(); bad=collections.defaultdict(list)
for k in keys:
    a,b=n[k],e[k]
    cls=[]
    if a[0]!=b[0]: cls.append('ATDT')
    if a[4]!=b[4]: cls.append('stockst')
    if a[7]!=b[7]: cls.append('rebst')
    if a[4]==b[4] and a[4]=='0' and a[5]!=b[5]: cls.append('stockr3')
    if a[4]==b[4] and a[4]=='0' and a[6]!=b[6]: cls.append('stockdg')
    if a[10].split()[:5]!=b[10].split()[:5]: cls.append('args')
    key='+'.join(cls) or 'identical'; c[key]+=1; bad[key].append(k)
for k,v in c.most_common(): print(k,v)
import json; json.dump({k:[list(x) for x in v[:400]] for k,v in bad.items()},open('cmp_bad.json','w'))
