import sys,collections
new={}
for l in open(sys.argv[1]):
    q=l.rstrip('\n').split('\t')
    if l.startswith('#'): continue
    r3,f1=q[4],q[6]
    need='i' if r3 in('always','some') else ('d' if f1 in('always','some') else '-')
    new[(q[0],q[1])]=(need,q)
old={}
for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/evidence/ret_type_audit_dec19/ret_need.tsv'):
    q=l.rstrip('\n').split('\t')
    if l.startswith('#'): continue
    old[(q[0],q[1])]=q
M=collections.Counter(); ex=collections.defaultdict(list)
for k,(n,q) in new.items():
    if k in old:
        o=old[k][6]; M[(o,n)]+=1; ex[(o,n)].append(k[1])
for k,v in sorted(M.items()): print(k,v,ex[k][:3] if k[0]!=k[1] else '')
print('missing in old',sum(1 for k in new if k not in old))
