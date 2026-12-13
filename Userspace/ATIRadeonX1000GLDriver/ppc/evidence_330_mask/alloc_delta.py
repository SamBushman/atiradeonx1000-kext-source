import sys
from collections import Counter
def load(p): return [l.split() for l in open(p)]
S=load(sys.argv[1]);R=load(sys.argv[2])
first=next(i for i,e in enumerate(S) if e[0]=='m' and e[1]=='3c' and i>380)   # keymgr/dlopen block, first stock-only event
ex=set([first,first+1])
# 0xc mallocs after that point that have no counterpart: the registry copies = 253 of the m 0xc events after `first`
cs=[i for i,e in enumerate(S) if i>first+1 and e[0]=='m' and e[1]=='c']
ex|=set(cs[:253])
S2=[e for i,e in enumerate(S) if i not in ex]
print('stock events %d, stock-only %d (m 0x3c x1, calloc 0x14 x1, m 0xc x253 = %d chunks of 16 B -> 0x40+0x20+0xfd0 = 0x%x), remaining %d, rebuilt %d'%(len(S),len(ex),253,0x40+0x20+253*16,len(S2),len(R)))
ok=all(a[0]==b[0] and a[1]==b[1] for a,b in zip(S2,R)); print('remaining (op,size) sequences identical:',ok and len(S2)==len(R))
c=Counter(); odd=[]
for i,(a,b) in enumerate(zip(S2,R)):
    if a[0] in 'mc':
        d=int(a[2],16)-int(b[2],16); pos='before' if i<first else 'after'
        c[(pos,hex(d) if d>=0 else '-'+hex(-d))]+=1
        if d not in (0,0x1030): odd.append((i,a[0],a[1],a[2],b[2],d))
for k,v in sorted(c.items()): print(k,v)
print('events whose delta is neither 0 nor +0x1030:')
for o in odd: print('  #%d %s size 0x%s stock %s rebuilt %s delta %s'%(o[0],o[1],o[2],o[3],o[4],('+' if o[5]>0 else '-')+hex(abs(o[5]))))
