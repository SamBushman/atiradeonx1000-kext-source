import sys,re,collections
# an_gleng.py LEDGER HEAD_OUT COVOUT BLOCKS [SAME_OUT ROT_OUT]  : per-trial block credit for GLEngine rows (fork H Dec 19, chain35)
led,head,cov,blk=sys.argv[1:5]; same=sys.argv[5] if len(sys.argv)>5 else None; rot=sys.argv[6] if len(sys.argv)>6 else None
ID={}; 
for l in open(led):
    q=l.rstrip('\n').split('\t')
    if not l.startswith('#') and len(q)>=4 and q[0].isdigit(): ID[q[1]]=q[0]
NM={v:k for k,v in ID.items()}
B={}
for l in open(blk):
    p=l.split()
    if len(p)>=2: B[p[0]]=set(p[1].split(','))
def parse(f):
    S=collections.defaultdict(dict)   # name -> trial -> (dt,sst,rst)
    if not f: return S
    for l in open(f,errors='replace'):
        if l.startswith(('AT ','DT ')):
            m=re.match(r'(AT|DT) (\S+)\s+trial (\d+).*?stock st=(\d+).*?rebuilt st=(\d+)',l)
            if m: S[m.group(2)][int(m.group(3))]=(m.group(1)=='DT',int(m.group(4)),int(m.group(5)))
    return S
H=parse(head); SM=parse(same); RT=parse(rot)
SAME_RAN = bool(same) and any(l.startswith('fnfuzz:') and ' 0 differ' in l for l in open(same,errors='replace')) or (bool(same) and any(l.startswith('fnfuzz:') for l in open(same,errors='replace')))
groups=collections.defaultdict(list); cur={}
for x in open(cov):
    q=x.split()
    if len(q)<4: continue
    r=q[0]
    if cur.get(r)!=q[1]+q[2]: cur[r]=q[1]+q[2]; groups[r].append([])
    groups[r][-1].append(q[-1])
out=[]
for nm,t in H.items():
    rid=ID.get(nm); n=len(t); dt=sum(1 for v in t.values() if v[0]); ok=sum(1 for v in t.values() if v[1]==0)
    why=[]
    if dt: why.append('realDT=%d'%dt)
    if ok<20: why.append('stock-normal<20(%d)'%ok)
    if same is not None:
        s=SM.get(nm,{}); sd=sum(1 for v in s.values() if v[0])
        if not SAME_RAN: why.append('no-same')
        elif sd: why.append('scDT=%d'%sd)
    if rot is not None:
        r=RT.get(nm,{}); rd=sum(1 for v in r.values() if v[0]); bn=sum(1 for v in r.values() if v[0] and v[1]==0 and v[2]==0)
        if rd<20 or bn<20: why.append('rot-not-discriminating(DT %d both-normal %d)'%(rd,bn))
    blocks=B.get(rid,set()); gl=groups.get(rid,[])
    hit=set()
    for tr,v in t.items():
        if tr>=len(gl): continue
        hit.update(gl[tr] if v[1]==0 else gl[tr][:-1])
    unc=sorted(blocks-hit)
    out.append((nm,rid,len(blocks),len(blocks&hit),','.join(why) or 'ok',len(unc),','.join(unc) or '-',','.join(sorted(blocks)) or '-'))
for o in sorted(out): print('\t'.join(map(str,o)))
