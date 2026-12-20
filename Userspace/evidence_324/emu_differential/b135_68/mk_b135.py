#!/usr/bin/env python3
# true-extent stock block leaders for GLDriver ledger rows: proof_cov.cfg over [addr, max(ledger size, next stock function address in PROOF_LEDGER.tsv)).
# Reproduces H's b135_IRInst.tsv for all 154 existing rows (0 mismatches). usage: mk_b135.py ledger.tsv out.tsv  (paths inside: stock image, PROOF_LEDGER.tsv)
import sys,struct,bisect
sys.path.insert(0,'/home/sam/g5logs/proof_ledger/wt/Tools/userspace'); sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import proof_cov, emurun as e
I=e.Img('/home/sam/g5logs/g181/emu/gld/stock_gld',0)
A=sorted(set(int(l.split('\t')[2],16) for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv') if l.startswith('GLDriver\t') and l.split('\t')[2].startswith('0x')))
def leaders(a,size):
    i=bisect.bisect_right(A,a); gap=max((A[i]-a) if i<len(A) else size,size)
    L=proof_cov.cfg(list(struct.unpack('>%dI'%(gap//4),I.mem[a:a+gap])),a); L=L[0] if isinstance(L,tuple) else L
    return sorted(L)
with open(sys.argv[2],'w') as o:
    for l in open(sys.argv[1]):
        p=l.rstrip('\n').split('\t')
        if l.startswith('#') or len(p)<6: continue
        o.write('%s\t%s\n'%(p[0],','.join('%x'%x for x in leaders(int(p[2],16),int(p[4])))))
