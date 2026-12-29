#!/usr/bin/env python3
"""G Dec 29: static targets: 6 NOP-ONLY rows + 8 IDENT/IDENT-DATAREF GLDriver NOT-ESTABLISHED rows. Reuses gaps_dec29_difflen_split.py setup (proof_static)."""
import sys,collections
sys.path.insert(0,'/home/sam/g5logs/proof_ledger/wt/Tools/userspace')
src=open('/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/gaps_dec29_difflen_split.py').read().split("c=collections.Counter(); res=[]")[0]
exec(src)
names6=['Block__appendInst','Block__prependInst','Block__insertInstBefore','Block__isAncestorOf','Program__freezeVRegs','IRInst__replaceExtraData']
rows={q[1]:q for q in st}
def nops(ws): 
    idx=[i for i,w in enumerate(ws) if w==NOP]; return idx
print('name\tclass\tstock_words\thead_words\tstock_nops@\thead_nops@\tbcl_or_pic\tnote')
for q in st:
    n=q[1]
    if n not in ne: continue
    cls=q[7]
    if not (n in names6 or cls in('IDENT','IDENT-DATAREF')): continue
    sa,ss,ha,hs=int(q[2],16),int(q[3]),int(q[4],16),int(q[5])
    sw=list(S.words(sa,ss)); hw=list(H.words(ha,hs))
    ns=nops(sw); nh=nops(hw)
    pic=any((w>>26)==16 and (w&0xffff)==5 for w in sw+hw) or any(w==0x429f0005 for w in sw+hw)
    ka=nopfree_key(sw,sa,S); kb=nopfree_key(hw,ha,H)
    eq=(ka==kb)
    print('%s\t%s\t%d\t%d\t%s\t%s\t%s\t%s'%(n,cls,len(sw),len(hw),ns,nh,pic,'NOP-STRIPPED-EQUAL' if eq else 'NOP-STRIPPED-DIFF'))
