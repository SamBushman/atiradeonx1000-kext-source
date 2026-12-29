import sys,re,collections
L='/home/sam/g5logs/proof_ledger/wt/Userspace/'
rn={}
for l in open(L+'proof_inputs/evidence/ret_type_audit_dec19/ret_need.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>=7 and p[0]=='GLDriver': rn[p[1]]=p[6]
nm={}
for l in open(L+'proof_inputs/nm/GLDriver.nm'):
    p=l.split()
    if len(p)==3 and p[1] in('T','t'): nm[p[2]]=int(p[0],16)
E=lambda f: set(l.rstrip('\n').split('\t')[1] for l in open(f) if l.startswith('45') or l.startswith('4') )
used=set()
for f in ('../dash168_dec29/ledger_gld_solo_typed_i.tsv','../gld_solo2_dec29/ledger_gld_solo2.tsv','../gld_solo34_dec29/ledger_gld_solo3.tsv','../gld_solo34_dec29/ledger_gld_solo4.tsv'):
    for l in open(f):
        p=l.rstrip('\n').split('\t')
        if len(p)>=3 and not l.startswith('#'): used.add(p[1])
pool=[]
cnt=collections.Counter()
for l in open(L+'PROOF_LEDGER.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[0]!='GLDriver' or p[5]!='NO-EVIDENCE': continue
    name=p[1]; sa=int(p[2],16); sz=int(p[3]); sh=p[4]; ha=int(p[11],16) if p[11].startswith('0x') else -1
    cnt['noev']+=1
    if name in used: cnt['used']+=1; continue
    if nm.get(name)!=ha: cnt['headmismatch']+=1; continue
    need=rn.get(name,'?')
    if need not in('i','iu','-'): cnt['need_'+need]+=1; continue
    pool.append((name,sa,sz,sh,ha,need))
print(dict(cnt),len(pool),collections.Counter(x[3] for x in pool))
rank={'leaf':0,'loops':1,'calls':2,'loops+calls':3}
pool.sort(key=lambda x:(rank.get(x[3],4),x[2],x[1]))
for k,(lo,hi) in enumerate(((0,100),(100,200)),5):
    with open('rows_batch%d.tsv'%k,'w') as o:
        for x in pool[lo:hi]: o.write('GLDriver\t%s\t0x%x\t%d\t%s\t0x%x\t%s\t%s\t-\n'%(x[0],x[1],x[2],x[3],x[4],'NO-EVIDENCE',{'i':'i','iu':'i','-':'v'}[x[5]]))
print([ (x[3],x[2]) for x in pool[:3]],[ (x[3],x[2]) for x in pool[99:101]],[ (x[3],x[2]) for x in pool[199:200]])
