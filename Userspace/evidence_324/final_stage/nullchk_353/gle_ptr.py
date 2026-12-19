import sys,re,bisect,collections
import screen
S,_=screen.load('/tmp/ge_s.dis'); sa=sorted(S)
led={}
for l in open('/home/sam/g5logs/g181/wt_fix/Userspace/GLEngine/ppc/ledger.tsv'):
    r=l.split('\t')
    if len(r)>=3 and r[0].startswith('0x'): led[r[2]]=(int(r[0],16),int(r[1]))
res=collections.defaultdict(list)
for line in open('gle_candidates.txt'):
    n,a,cls,rest=line.split(' ',3)
    if cls=='EH' or 'LOADED' not in cls and 'ARGREG' not in cls and 'OTHER' in cls and False: pass
    for m in re.finditer(r"\('([^']*)', '(0x[0-9a-f]+)'\)",rest):
        sig,addr=m.groups(); addr=int(addr,16)
        if addr not in S: continue
        op,args=S[addr]; p=[x.strip() for x in args.split(',')]
        t=p[-2] if op in('cmpwi','cmplwi') else (p[1] if op in('or.','mr.') and len(p)>1 else None)
        if not t or not t.startswith('r'): continue
        idx=[x for x in sa if addr<x<=addr+0x80]; use=False
        for x in idx:
            o,aa=S[x]
            if re.search(r'\(%s\)'%t,aa) and (o.startswith(('l','st'))): use=True;break
            if aa.split(',')[0].strip()==t and not o.startswith(('cmp','st','b')): break
        if use: res[n].append((hex(addr),sig))
print(len(res))
for n,v in res.items(): print(n,v)
