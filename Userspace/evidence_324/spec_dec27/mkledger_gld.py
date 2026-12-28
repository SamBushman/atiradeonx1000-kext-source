#!/usr/bin/env python3
"""mkledger_gld.py CORPUS REGEX [STATES] > ledger.tsv : emulator ledger from PROOF_LEDGER rows (stock addr, head addr from head image symbols, size, sigdecl, ret_need). Fork G Dec 27."""
import sys,re
sys.path.insert(0,'/home/sam/g5logs/proof_ledger/wt/Tools/userspace'); sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import sigdecl, emurun as e
WT='/home/sam/g5logs/proof_ledger/wt/'
corpus,rx=sys.argv[1],re.compile(sys.argv[2]); states=set((sys.argv[3] if len(sys.argv)>3 else 'NOT-ESTABLISHED,NO-EVIDENCE,UNCOVERED').split(','))
H=e.Img({'GLDriver':'gld/h7_gld','GLEngine':'gleng_h7'}[corpus],0); hd={}
for n,t,a in H.syms: hd.setdefault(n,a)
D=sigdecl.decl_sigs(WT,corpus)
need={}
for l in open(WT+'Userspace/proof_inputs/evidence/ret_type_audit_dec19/ret_need.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[0]==corpus: need[p[1]]=p[6]
rows=[]
for l in open(WT+'Userspace/PROOF_LEDGER.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[0]!=corpus or not p[2].startswith('0x') or p[5] not in states or not rx.search(p[1]): continue
    if p[1] not in hd: print('# nohead',p[1],file=sys.stderr); continue
    rows.append((p[1],p[2][2:],'%x'%hd[p[1]],p[3],D.get(p[1]) or '-',need.get(p[1],'i')))
anc={'GLDriver':('_gldAllocVertexBuffer','1b1e0','1b090')}[corpus]
print('#anchor\t'+'\t'.join(anc))
for i,r in enumerate(rows): print('%d\t%s'%(1000+i,'\t'.join(r)))
