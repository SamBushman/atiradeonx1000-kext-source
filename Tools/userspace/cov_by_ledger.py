import sys,struct,re
cov=set(struct.unpack('>I',d[i:i+4])[0] for d in [open(sys.argv[1],'rb').read()] for i in range(0,len(d)-3,4))
nm={}
for l in open(sys.argv[2]):
    p=l.split()
    if len(p)==3 and p[1] in 'Tt': nm.setdefault(p[2],int(p[0],16))
rows=[l.rstrip('\n').split('\t') for l in open(sys.argv[3]) if not l.startswith('#')]
tot=ent=0; miss=0; notent=[]
for r in rows:
    if len(r)<3: continue
    name=r[2]; tot+=1
    a=nm.get(name) or nm.get('_'+name)
    if a is None: miss+=1; continue
    if a in cov: ent+=1
    else: notent.append(name)
print('ledger rows %d, not found in image nm %d, entered %d of %d found (%.1f%% of all rows)'%(tot,miss,ent,tot-miss,100.0*ent/tot))
