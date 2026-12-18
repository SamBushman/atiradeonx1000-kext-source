import sys,bisect,re
sys.argv=['x',sys.argv[1]]
src=open('eh3.py').read()
exec(src.split("led={}")[0])
# need first-deref address per register: recompute with tracking
def analyse(a,end):
    i=bisect.bisect_left(sa,a); j=bisect.bisect_left(sa,end); idx=sa[i:j]; ins=[S[x] for x in idx]
    tg={}  # target -> list of source addrs
    for k,(op,args) in enumerate(ins):
        if op.startswith('b') and op not in('blr','bctr','bctrl','bl','bla','blrl'):
            t=args.split(',')[-1].strip()
            try: tg.setdefault(int(t,16),[]).append(idx[k])
            except: pass
    der={}; res=[]
    for k,(op,args) in enumerate(ins):
        p=[x.strip() for x in args.split(',')]
        hit=None
        if op in('cmpwi','cmplwi') and p[-1] in s2.ZERO and p[-2] in der and any(y[0].startswith(('beq','bne','bgt','blt','ble','bge')) for y in ins[k+1:k+25]): hit=p[-2]
        if op in('or.','mr.') and len(p)>1 and p[1] in der: hit=p[1]
        if hit:
            d=der[hit]; X=idx[k]
            # reachable from a branch located before first deref (and after def)? => artefact
            art=any(s<d for s in tg.get(X,[]) ) or (any(s<d for t,ss in tg.items() if X-0x40<=t<=X for s in ss))
            res.append((hex(X),hit,'ARTEFACT(branch-in before deref)' if art else 'DOMINATED?'))
        m=re.match(r'^(?:0x[0-9a-f]+|-?\d+|[A-Za-z_][\w.@+-]*)\((r\d+)\)$',p[-1]) if p else None
        if m and op in s2.LD and m.group(1)!='r1': der.setdefault(m.group(1),idx[k])
        isdef=p and not op.startswith(('st','b','cmp','mtspr','nop'))
        if isdef: der.pop(p[0],None)
        if isdef and m and m.group(1)!='r1' and m.group(1)!=p[0]: der.setdefault(m.group(1),idx[k])
        if op in('bl','bla','bctrl'):
            for r in ('r0','r2','r3','r4','r5','r6','r7','r8','r9','r10','r11','r12'): der.pop(r,None)
    return res
led={}
for l in open('/home/sam/g5logs/g181/wt_fix/Userspace/ATIRadeonX1000GLDriver/ppc/ledger.tsv'):
    r=l.split('\t')
    if len(r)>=3 and r[0].startswith('0x'): led[r[2]]=(int(r[0],16),int(r[1]))
tot={'A':0,'D':0}
for r in rows:
    n=r[0]; a,sz=led[n]
    if sz<12: continue
    f=flagged(a,a+sz); eh=[x for x in f if x[1] in('b','blr','bctr')]
    if len(eh)>=int(re.match(r'\[(\d+)',r[2]).group(1))-int(re.match(r'\[\d+, \d+, (\d+)',r[2]).group(1)): continue
    an=analyse(a,a+sz); print(n,hex(a),r[2],[x for x in an])
