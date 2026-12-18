import sys,bisect,re
import screen2 as s2
from screen import load
S,_=load('/tmp/g59_sall.dis'); sa=sorted(S)
rows=[l.split('\t') for l in open(sys.argv[1]) if l.strip()]
def flagged(a,end):
    i=bisect.bisect_left(sa,a); j=bisect.bisect_left(sa,end); idx=sa[i:j]; ins=[S[x] for x in idx]
    der=set(); out=[]
    for k,(op,args) in enumerate(ins):
        p=[x.strip() for x in args.split(',')]
        if op in('cmpwi','cmplwi') and p[-1] in s2.ZERO and p[-2] in der and any(y[0].startswith(('beq','bne','bgt','blt','ble','bge')) for y in ins[k+1:k+25]): out.append((idx[k],ins[k-1][0] if k else ''))
        if op in('or.','mr.') and len(p)>1 and p[1] in der: out.append((idx[k],ins[k-1][0] if k else ''))
        m=re.match(r'^(?:0x[0-9a-f]+|-?\d+|[A-Za-z_][\w.@+-]*)\((r\d+)\)$',p[-1]) if p else None
        if m and op in s2.LD and m.group(1)!='r1': der.add(m.group(1))
        isdef=p and not op.startswith(('st','b','cmp','mtspr','nop'))
        if isdef: der.discard(p[0])
        if isdef and m and m.group(1)!='r1' and m.group(1)!=p[0]: der.add(m.group(1))
        if op in('bl','bla','bctrl'):
            for r in ('r0','r2','r3','r4','r5','r6','r7','r8','r9','r10','r11','r12'): der.discard(r)
    return out
led={}
for l in open('/home/sam/g5logs/g181/wt_fix/Userspace/ATIRadeonX1000GLDriver/ppc/ledger.tsv'):
    r=l.split('\t')
    if len(r)>=3 and r[0].startswith('0x'): led[r[2]]=(int(r[0],16),int(r[1]))
eh=0;real=[]
for r in rows:
    n=r[0]; a,sz=led[n]; f=flagged(a,a+sz); m=re.match(r'\[(\d+), (\d+), (\d+)',r[2]); lost=int(m.group(1))-int(m.group(3))
    e=sum(1 for x in f if x[1] in('b','blr','bctr'))
    if e>=lost: eh+=1
    else: real.append((n,hex(a),lost,e,len(f)))
print('functions',len(rows),'lost tests all in landing-pad-style code:',eh,'remaining',len(real))
for x in real: print(x)
