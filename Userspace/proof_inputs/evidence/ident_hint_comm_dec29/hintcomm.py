#!/usr/bin/env python3
"""G Dec 29: IDENT-HINT-COMM itemisation + per-row mutation controls.
Allowed normalisations (coordinator ruling Dec 29): (1) conditional bc branch-prediction hint bit (BO bit 0x01<<... 'y' bit, only when branch is conditional); (2) operand order of integer ADD (xo 266), AND (28), OR (444), XOR (316), NOR (124), MULLW (235) when rA/rB are the only difference and Rc/OE bits are identical (results, CR0 for Rc, XER OV/SO for OE are symmetric).
Never: subf-like, shifts, carry-chain ops, FP ops, compares."""
import sys,struct
sys.path.insert(0,'/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/diff175_dec29')
import canon
from canon import *
ROWS=['Array4__contains','BitSet__testAnyLane','vpStateCacheInsert','extvsStateCacheInsert']
COMM={266:'add',28:'and',444:'or',316:'xor',124:'nor',235:'mullw'}
from capstone import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
def dis(w,a):
    x=list(md.disasm(struct.pack('>I',w),a)); return (x[0].mnemonic+' '+x[0].op_str) if x else '.long %08x'%w
# strict version of the key: only allowed ops sorted; any other diff stays
def mutate_key(ws,start,img): return canon.key(ws,start,img)
items=[]
summary=[]
for n in ROWS:
    q=[x for x in st if x[1]==n][0]; sa,ss,ha,hs=int(q[2],16),int(q[3]),int(q[4],16),int(q[5])
    sw=list(S.words(sa,ss)); hw=list(H.words(ha,hs))
    ks=canon.key(sw,sa,S); kh=canon.key(hw,ha,H)
    ident=(ks==kh)
    # itemise: strip nops from both, pair positionally
    sn=[(i,w) for i,w in enumerate(sw) if w!=NOP]; hn=[(i,w) for i,w in enumerate(hw) if w!=NOP]
    nd=0
    for (i,a),(j,b) in zip(sn,hn):
        ba=ps.decode_branch(a,sa+4*i); bb=ps.decode_branch(b,ha+4*j)
        if ba and bb and ba[0]=='bc' and bb[0]=='bc' and (a^b)&0xffff0003==0x00200000 and ((a>>21)&31)&0b10100!=0b10100 and (a&0xffff0003)^0x00200000==(b&0xffff0003) or (ba and bb and ba[0]=='bc' and (a&0xffdf0003)==(b&0xffdf0003) and a!=b and ((a>>21)&31)&0b10100!=0b10100 and ((a^b)&0x00200000)):
            items.append((n,'hint-bit',hex(sa+4*i),dis(a,sa+4*i),hex(ha+4*j),dis(b,ha+4*j),'BO y-bit differs only; same BO other bits, BI, AA, LK; internal target index equal (key check); no architectural effect'))
        elif a!=b and (a>>26)==31 and (b>>26)==31 and ((a>>1)&0x3ff)==((b>>1)&0x3ff) and ((a>>1)&0x3ff) in COMM and (a&~((0x1f<<16)|(0x1f<<11))&0xffffffff)==(b&~((0x1f<<16)|(0x1f<<11))&0xffffffff) and ((a>>16)&31)==((b>>11)&31) and ((a>>11)&31)==((b>>16)&31):
            xo=(a>>1)&0x3ff
            items.append((n,'commutative',hex(sa+4*i),dis(a,sa+4*i),hex(ha+4*j),dis(b,ha+4*j),'%s: same rD, rA<->rB swapped, identical Rc=%d OE=%d; integer result, CR0 (Rc) and XER OV/SO (OE) symmetric'%(COMM[xo],a&1,(a>>10)&1)))
        elif a!=b:
            if not (ba and bb and ba[1]!=bb[1] and ba[2]==bb[2]):   # plain target relocation covered by key
                items.append((n,'OTHER',hex(sa+4*i),dis(a,sa+4*i),hex(ha+4*j),dis(b,ha+4*j),'not covered by IDENT-HINT-COMM rule (relocated branch/call target: equal after resolve)'))
    # mutation controls
    ctl=[]
    # M1 bit flip of a non-branch word
    mh=list(hw); done=False
    for i,w in enumerate(mh):
        if w!=NOP and ps.decode_branch(w,ha+4*i) is None:
            m=list(hw); m[i]^=0x8; ctl.append(('bitflip@%d'%i, canon.key(m,ha,H)!=ks)); break
    # M2 flip a non-hint BO bit (BO bit 0x02<<21? use the 0x00800000 bit) of the first conditional branch
    for i,w in enumerate(hw):
        br=ps.decode_branch(w,ha+4*i)
        if br and br[0]=='bc':
            m=list(hw); m[i]^=0x01000000; ctl.append(('BO-nonhint-bit@%d'%i, canon.key(m,ha,H)!=ks)); 
            m=list(hw); m[i]^=0x00200000; ctl.append(('hint-flip@%d(expected NOT detected)'%i, canon.key(m,ha,H)==ks)); break
    # M3 commutative xo -> subf (xo 40) in a commutative item word; or swap operands of non-commutative sub/shift
    done=False
    for i,w in enumerate(hw):
        if (w>>26)==31 and ((w>>1)&0x3ff) in COMM:
            m=list(hw); m[i]=(w&~(0x3ff<<1))|(40<<1)    # subf rD,rA,rB
            ctl.append(('commutative->subf@%d'%i, canon.key(m,ha,H)!=ks)); done=True; break
    # M4 swapped non-commutative op: put a subf with swapped operands over a commutative add (rA<->rB) in HEAD: subf rD,rB,rA vs stock add must differ
    for i,w in enumerate(hw):
        if (w>>26)==31 and ((w>>1)&0x3ff)==266:
            m=list(hw); ra=(w>>16)&31; rb=(w>>11)&31
            m[i]=(w&~(0x1f<<16)&~(0x1f<<11)&~(0x3ff<<1))|(rb<<16)|(ra<<11)|(40<<1)
            ctl.append(('swapped-noncomm(subf)@%d'%i, canon.key(m,ha,H)!=ks)); break
    # M5 retarget an internal branch
    for i,w in enumerate(hw):
        br=ps.decode_branch(w,ha+4*i)
        if br and br[0]=='bc' and ha<=br[1]<ha+4*len(hw):
            m=list(hw); m[i]=(w&0xffff0003)|((w+4)&0xfffc); ctl.append(('retarget@%d'%i, canon.key(m,ha,H)!=ks)); break
    summary.append((n,'%x'%sa,'%x'%ha,ident,ctl))
o=open('IDENT_HINT_COMM_items.tsv','w'); o.write('row\tkind\tstock_addr\tstock_insn\thead_addr\thead_insn\treason\n')
for it in items: o.write('\t'.join(it)+'\n')
for s in summary: print(s)
print(sum(1 for i in items if i[1]=='OTHER'),'OTHER items')
import collections; print(collections.Counter((i[0],i[1]) for i in items))
