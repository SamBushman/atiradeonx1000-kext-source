import re,sys,collections
def load(p):
    d=collections.OrderedDict()
    for l in open(p,errors='replace'):
        m=re.match(r'^([0-9a-f]{8})\t(\S+)\t?(.*)$',l.rstrip('\n'))
        if m: d[int(m.group(1),16)]=(m.group(2),m.group(3))
    return d
S=load('/tmp/g59_sall.dis'); H=load('/tmp/g59_h.dis')
sa=sorted(S); ha=sorted(H)
import bisect
def instrs(D,A,addr,n):
    i=bisect.bisect_left(A,addr); return [D[a] for a in A[i:i+n]]
nm={}
for l in open('/tmp/g59_h.nm'):
    p=l.split()
    if len(p)==3: nm.setdefault(p[2],int(p[0],16))
led=[l.rstrip('\n').split('\t') for l in open(sys.argv[1])]
N=int(sys.argv[2]) if len(sys.argv)>2 else 24
cmp0=re.compile(r'^cmp[l]?wi$'); 
def has_null_cmp(ins,reg=None):
    for op,args in ins:
        if cmp0.match(op):
            a=args.split(',')
            if len(a)>=3 and a[2].strip() in ('0x0','0','__mh_bundle_header') and (reg is None or a[1].strip()==reg): return True
    return False
rows=[];miss=0
for r in led:
    try: addr=int(r[0],16); size=int(r[1]); name=r[2]
    except: continue
    if size<8: continue
    si=instrs(S,sa,addr,N)
    if not has_null_cmp(si,'r3'): continue
    h=nm.get(name) or nm.get('_'+name)
    if h is None: miss+=1; rows.append((name,hex(addr),'NOHEAD')); continue
    hi=instrs(H,ha,h,N+8)
    rows.append((name,hex(addr),'HEAD_HAS_CMP' if has_null_cmp(hi) else 'HEAD_LACKS'))
c=collections.Counter(r[2] for r in rows); print(c, 'ledger rows',len(led))
for r in rows:
    if r[2]=='HEAD_LACKS': print('\t'.join(r))
