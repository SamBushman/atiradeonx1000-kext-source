import sys
sys.path.insert(0,'/home/sam/g5logs/proof_ledger/wt/Tools/userspace')
src=open('/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/gaps_dec29_difflen_split.py').read().split("c=collections.Counter(); res=[]")[0]
exec(src)
names6=['Block__appendInst','Block__prependInst','Block__insertInstBefore','Block__isAncestorOf','Program__freezeVRegs','IRInst__replaceExtraData']
print('row\tbase_equal\tmut_bitflip_detected\tmut_branch_retarget_detected\tmut_extra_nop_inside_branch_span_detected')
for n in names6:
    q=[x for x in st if x[1]==n][0]
    sa,ss,ha,hs=int(q[2],16),int(q[3]),int(q[4],16),int(q[5])
    sw=list(S.words(sa,ss)); hw=list(H.words(ha,hs))
    ka=nopfree_key(sw,sa,S)
    base=ka==nopfree_key(hw,ha,H)
    # (1) flip a bit in the first non-nop, non-branch word of head
    mut=list(hw); det1=None
    for i,w in enumerate(mut):
        if w!=NOP and ps.decode_branch(w,ha+4*i) is None: mut[i]=w^0x1; break
    det1=nopfree_key(mut,ha,H)!=ka
    # (2) retarget the first internal conditional branch by +1 non-nop instruction
    mut=list(hw); det2='n/a'
    for i,w in enumerate(mut):
        br=ps.decode_branch(w,ha+4*i)
        if br and not br[2] and ha<=br[1]<ha+4*len(hw) and w!=NOP:
            if (w>>26)==16: mut[i]=(w&0xffff0003)|((w+4)&0xfffc)
            else: mut[i]=(w&0xfc000003)|((w+4)&0x03fffffc)
            det2=nopfree_key(mut,ha,H)!=ka; break
    # (3) swap a nop with the instruction before the first internal branch target (changes the retarget index)
    mut=list(hw); det3='n/a'
    for i in range(1,len(mut)-1):
        if mut[i]==NOP and mut[i-1]!=NOP:
            mut[i-1],mut[i]=mut[i],mut[i-1]; det3=nopfree_key(mut,ha,H)!=ka; break
    print('%s\t%s\t%s\t%s\t%s'%(n,base,det1,det2,det3))
