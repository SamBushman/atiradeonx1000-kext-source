#!/usr/bin/env python3
# tailscan.py STOCK_DIR EXTENT_ALL : for every ledger row, find unconditional b (non-link) targets outside the row's true extent [addr, addr+gap); classify
# target as ENTRY (equals another ledger row's stock address = ordinary tail call), INSIDE:<row> (inside another row's extent) or UNOWNED. fork H Dec 20
import os,sys,struct,re
sys.path.insert(0,'Tools/userspace')
import machoutil,proof_cov
from proof_extent import STOCK
stock,ext=sys.argv[1:3]
gap={}
for l in open(ext):
    q=l.rstrip('\n').split('\t')
    if not l.startswith('#') and len(q)>=6: gap[(q[0],int(q[1],16))]=int(q[4])
rows=[]
for l in open('Userspace/PROOF_LEDGER.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[0].startswith('#'): continue
    c,n,ad,sz,st=p[0],p[1],int(p[2],16),int(p[3]),p[5]
    rows.append((c,n,ad,gap.get((c,ad),sz),st))
byc={}
for r in rows: byc.setdefault(r[0],[]).append(r)
imgs={}
out=[]
for c,rs in byc.items():
    if c not in STOCK: continue
    im=imgs.setdefault(c,machoutil.load(os.path.join(stock,STOCK[c])))
    ents={r[2]:r[1] for r in rs}
    rng=sorted((r[2],r[2]+r[3],r[1]) for r in rs)
    for (c_,n,ad,g,st) in rs:
        if g<4: continue
        try: raw=im.read(ad,g)
        except Exception: continue
        ws=list(struct.unpack('>%dI'%(g//4),raw[:g//4*4]))
        while ws and ws[-1]==0x60000000: ws.pop()
        if not ws: continue
        L,fl,seen=proof_cov.cfg(ws,ad,True) if True else (None,None,None)
        end=ad+4*len(ws)
        for pc in sorted(seen):
            w=ws[(pc-ad)//4]
            if (w>>26) in (16,18) and not (w&1):
                kind,tgt,lk=proof_cov.decode_branch(w,pc)
                if not (ad<=tgt<end):
                    if tgt in ents: cl='ENTRY:'+ents[tgt]
                    else:
                        o=[x[2] for x in rng if x[0]<=tgt<x[1] and x[2]!=n]
                        cl='INSIDE:'+o[0] if o else 'UNOWNED'
                    sc=im.sec_at(tgt); sn=(sc['name'] if sc else '?')
                    out.append((c,n,'0x%x'%ad,st,'0x%x'%pc,'0x%x'%tgt,cl,sn))
for o in out:
    if not o[6].startswith('ENTRY') and o[7]=='__text': print('\t'.join(o))
print('# total tail-b to ENTRY (ordinary tail calls):',sum(1 for o in out if o[6].startswith('ENTRY')),file=sys.stderr)
