import re,glob,sys,collections
# stock functions from corpus comments
rng=[]
for f in glob.glob('Userspace/GLEngine/ppc/part_*.c'):
    for l in open(f,errors='replace'):
        m=re.match(r'/\* (\S+) @ 0x([0-9a-f]+) \((\d+) bytes\) \*/',l)
        if m: rng.append((int(m.group(2),16),int(m.group(3)),m.group(1)))
rng.sort()
def parse_stock(path):
    ins=[];  
    for l in open(path,errors='replace'):
        t=l.rstrip('\n').split('\t')
        if len(t)>=2 and re.fullmatch(r'[0-9a-f]{8}',t[0]): ins.append((int(t[0],16),t[1].strip(),t[2].strip() if len(t)>2 else ''))
    return ins
st=parse_stock(sys.argv[1]); 
import bisect
starts=[r[0] for r in rng]
sf=collections.OrderedDict()
for a,op,ar in st:
    i=bisect.bisect_right(starts,a)-1
    if i>=0 and a<rng[i][0]+rng[i][1]: sf.setdefault(rng[i][2],[]).append((a,op,ar))
rf=collections.OrderedDict(); cur=None
for l in open(sys.argv[2],errors='replace'):
    l=l.rstrip('\n'); m=re.match(r'^([A-Za-z_$.][^\s:]*):\s*$',l)
    if m: cur=m.group(1); rf.setdefault(cur,[]); continue
    t=l.split('\t')
    if cur and len(t)>=2 and re.fullmatch(r'[0-9a-f]{8}',t[0]): rf[cur].append((t[1].strip(),t[2].strip() if len(t)>2 else ''))
rows=[]
for n,ins in sf.items():
    ops=[o for _,o,_ in ins]
    stail = 'bctr' in ops and 'bctrl' not in ops and 'bl' not in ops and 'mfspr' not in [o for o,a in [(o,a) for _,o,a in ins] if 'lr' in a]
    stail_ind = ops.count('bctr')>=1 and 'bctrl' not in ops
    if n in rf:
        r=[o for o,_ in rf[n]]
        if stail_ind and 'bctrl' in r and 'bctr' not in r: rows.append((n,len(ops),len(r)))
for r in rows: print(*r)
print('# rows',len(rows),file=sys.stderr)
