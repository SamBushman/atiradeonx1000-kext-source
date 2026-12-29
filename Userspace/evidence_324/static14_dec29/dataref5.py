import sys
sys.path.insert(0,'/home/sam/g5logs/proof_ledger/wt/Tools/userspace')
src=open('/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/gaps_dec29_difflen_split.py').read().split("c=collections.Counter(); res=[]")[0]
exec(src)
from capstone import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
import struct
def dis(w,a): 
    for i in md.disasm(struct.pack('>I',w),a): return '%s %s'%(i.mnemonic,i.op_str)
    return '.long %08x'%w
for n in ['_gldFlush','gld_submitRingIfNeeded','recordFlagsPending20','recordFlagsPending2','gldEmitPacket_reg880']:
    q=[x for x in st if x[1]==n][0]
    sa,ss,ha,hs=int(q[2],16),int(q[3]),int(q[4],16),int(q[5])
    sw=list(S.words(sa,ss)); hw=list(H.words(ha,hs))
    sk=[(i,w) for i,w in enumerate(sw) if w!=NOP]; hk=[(i,w) for i,w in enumerate(hw) if w!=NOP]
    print('==',n,hex(sa),hex(ha))
    for (i,a),(j,b) in zip(sk,hk):
        if a!=b: print('  stock %x: %s   | head %x: %s'%(sa+4*i,dis(a,sa+4*i),ha+4*j,dis(b,ha+4*j)))
