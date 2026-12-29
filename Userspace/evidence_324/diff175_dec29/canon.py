#!/usr/bin/env python3
"""G Dec 29: canonicalising static key = nopfree_key + (1) ignore branch prediction hint bit (BO bit 0x01 of conditional bc, architecturally a no-op),
(2) commutative X-form ops with rA/rB sorted (add and or xor nor nand eqv mullw mulhw mulhwu adc(e)), (3) cmp operand swap is NOT folded here (needs SMT)."""
import sys
sys.path.insert(0,'/home/sam/g5logs/proof_ledger/wt/Tools/userspace')
exec(open('/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/diff175_dec29/d175.py').read().split("NE={}")[0].split("print('DIFF")[0])
COMM={266,28,444,316,124,476,284,235,75,11,138}
def canon_word(w):
    op=w>>26
    if op==31:
        xo=(w>>1)&0x3ff
        if xo in COMM or (xo&0x1ff) in COMM and False:
            ra=(w>>16)&31; rb=(w>>11)&31
            if ra>rb: w=(w&~(0x1f<<16)&~(0x1f<<11))|(rb<<16)|(ra<<11)
    return w
def key(ws,start,img):
    keep=[i for i,w in enumerate(ws) if w!=NOP]
    newidx={}; k=0
    for i in range(len(ws)):
        newidx[i]=k
        if ws[i]!=NOP: k+=1
    end=start+4*len(ws); out=[]
    for n,i in enumerate(keep):
        w=ws[i]; pc=start+4*i; br=ps.decode_branch(w,pc)
        if br is None: out.append(canon_word(w)); continue
        kind,tgt,lk=br
        m=w&0xffff0003 if kind=='bc' else w&0xfc000003
        if kind=='bc':
            bo=(w>>21)&31
            if (bo&0b10100)!=0b10100: m&=~(1<<21)   # drop hint bit unless branch-always
        if start<=tgt<end and not lk: out.append((kind,'in',newidx[(tgt-start)//4],m)); continue
        r=img.resolve(tgt)
        out.append((kind,'unres',tgt,n) if r is None else (kind,r[0],r[1],m))
    return out
if __name__=='__main__':
    NE={}
    for l in open(PL+'PROOF_LEDGER.tsv'):
        q=l.rstrip('\n').split('\t')
        if q[0]=='GLDriver': NE[q[1]]=q
    rows=[q for q in st if q[7]=='DIFF' and NE.get(q[1],[0]*6)[5]=='NOT-ESTABLISHED']
    eq=[]
    for q in rows:
        sa,ss,ha,hs=int(q[2],16),int(q[3]),int(q[4],16),int(q[5])
        sw=list(S.words(sa,ss)); hw=list(H.words(ha,hs))
        if key(sw,sa,S)==key(hw,ha,H): eq.append(q)
    print(len(eq),[q[1] for q in eq])
