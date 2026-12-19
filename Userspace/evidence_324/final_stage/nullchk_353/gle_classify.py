import sys,re,bisect,collections
import screen
sdis,ndis,led,nl=sys.argv[1:5]
S,_=screen.load(sdis); sa=sorted(S); N,lab=screen.load(ndis); A=sorted(N); st=sorted(set(v for v in lab.values() if v))
def sigs(D,keys,a,end):
    i=bisect.bisect_left(keys,a); j=bisect.bisect_left(keys,end); idx=keys[i:j]; ins=[D[x] for x in idx]
    last={}; out=[]
    for k,(op,args) in enumerate(ins):
        p=[x.strip() for x in args.split(',')]
        t=None
        if op in('cmpwi','cmplwi') and p[-1] in screen.ZERO and any(y[0].startswith(screen.CB) for y in ins[k+1:k+25]): t=p[-2]
        elif op in('or.','mr.'): t=p[1] if len(p)>1 else None
        if t is not None:
            sig=last.get(t,'?'+t); eh=(k>0 and ins[k-1][0] in('b','blr','bctr'))
            out.append((sig,eh,idx[k]))
        if p and not op.startswith(('st','b','cmp','mtspr','nop')):
            last[p[0]]=op+' '+re.sub(r'\(r\d+\)','(r)',p[-1]) if op in('lwz','lbz','lhz','lha','lwzx','lfs','lfd') else op
        if op in('bl','bla','bctrl'):
            for r in ('r0','r2','r3','r4','r5','r6','r7','r8','r9','r10','r11','r12'): last[r]='call'
    return out
rows=[l.rstrip('\n').split('\t') for l in open(nl) if l.strip()]
byname={}
for l in open(led):
    r=l.split('\t')
    if len(r)>=3 and r[0].startswith('0x'): byname[r[2]]=(int(r[0],16),int(r[1]))
tot=collections.Counter(); cand=[]
for r in rows:
    n=r[0]; a,sz=byname[n]; s=sigs(S,sa,a,a+sz); h=lab.get(n) or lab.get('_'+n); k=bisect.bisect_right(st,h); e=st[k] if k<len(st) else h+sz; t=sigs(N,A,h,e)
    cs=collections.Counter(x[0] for x in s); ct=collections.Counter(x[0] for x in t); lost=cs-ct
    lost_list=[]; c2=dict(lost)
    for sig,eh,addr in s:
        if c2.get(sig,0)>0:
            c2[sig]-=1; lost_list.append((sig,eh,addr))
    if not lost_list: tot['no-lost-sig(count differs only by multiset/merge)']+=1; continue
    cls=set()
    for sig,eh,addr in lost_list:
        if eh: cls.add('EH'); 
        elif sig.startswith('?r') and sig[2:] in ('3','4','5','6','7','8','9','10'): cls.add('ARGREG')
        elif sig.startswith('?'): cls.add('SAVEDREG')
        elif sig.startswith('lw') or sig.startswith('lb') or sig.startswith('lh') or sig.startswith('lf'): cls.add('LOADED')
        else: cls.add('OTHER:'+sig.split()[0])
    key='+'.join(sorted(cls)); tot[key]+=1
    if cls-{'EH'}: cand.append((n,hex(a),key,[(x[0],hex(x[2])) for x in lost_list if not x[1]][:4]))
print('functions',len(rows)); 
for k,v in sorted(tot.items(),key=lambda x:-x[1]): print(v,k)
open('gle_candidates.txt','w').write('\n'.join('%s %s %s %s'%c for c in cand))
