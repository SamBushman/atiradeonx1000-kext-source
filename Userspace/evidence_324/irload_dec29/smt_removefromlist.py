#!/usr/bin/env python3
"""G Dec 29: SMT equivalence of IRLoadConst__removeFromList stock 0x10451c vs head 0x1c6e60 (straight-line, ends in bctr).
Executes the actual words (decoded with capstone) over symbolic regs + array memory; compares tail state: ctr/branch target, r1,r3,r4,r5,r12,
r13..r31, LR, the load list (addr,width in order), stores; r0,r2,r6..r11 (volatile, dead at callee entry per the callee audit) reported separately."""
import sys,struct,z3
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as _e
from capstone import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN); md.detail=True
IS=_e.Img('/home/sam/g5logs/proof_ledger/stock_dir/gld_ATIRadeonX1000GLDriver',0); IH=_e.Img('/home/sam/g5logs/g181/emu/gld/h7_gld',0)
def words(I,a,n): return list(struct.unpack('>%dI'%n,bytes(I.mem[a:a+4*n])))
def run(ws,a,R0,M0):
    R=dict(R0); loads=[]; ctr=None; M=M0
    for i,w in enumerate(ws):
        op=w>>26; rd=(w>>21)&31; ra=(w>>16)&31; rb=(w>>11)&31; d=w&0xffff
        sd=d-0x10000 if d&0x8000 else d
        if op==32: # lwz
            pass
        if op==32:
            ea=(R[ra] if ra else z3.BitVecVal(0,32))+sd; loads.append((ea,4)); 
            v=z3.Concat(*[z3.Select(M,ea+k) for k in range(4)]); R[rd]=v
        elif op==31 and ((w>>1)&0x3ff)==444 and not (w&1): # or / mr
            R[ra]=R[rd] if rd==rb else R[rd]|R[rb]
        elif op==31 and ((w>>1)&0x3ff)==467: # mtspr
            spr=((w>>16)&31)|(((w>>11)&31)<<5)
            if spr!=9 or (w&1): raise Exception('mtspr not CTR')
            ctr=R[rd]
        elif op==21: # rlwinm
            if w&1: raise Exception('Rc')
            sh=(w>>11)&31; mb=(w>>6)&31; me=(w>>1)&31
            x=z3.RotateLeft(R[rd],sh)
            mask=0
            for b in range(32):
                if (mb<=me and mb<=b<=me) or (mb>me and (b>=mb or b<=me)): mask|=1<<(31-b)
            R[ra]=x&mask
        elif op==19 and not (w&1) and ((w>>1)&0x3ff)==528: # bctr
            return R,loads,ctr,i
        else: raise Exception('unmodelled %08x'%w)
    raise Exception('no bctr')
R0={i:z3.BitVec('r%d'%i,32) for i in range(32)}; M0=z3.Array('M',z3.BitVecSort(32),z3.BitVecSort(8))
def check(sw,hw):
    RS,LS,CS_,_=run(sw,0,R0,M0); RH,LH,CH,_=run(hw,0,R0,M0)
    s=z3.Solver(); res={}
    def prove(name,a,b):
        s.push(); s.add(a!=b); r=s.check(); s.pop(); res[name]=(r==z3.unsat)
    prove('ctr',CS_,CH)
    for r in (1,3,4,5,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31): prove('r%d'%r,RS[r],RH[r])
    res['loads_same_order']=len(LS)==len(LH)
    if res['loads_same_order']:
        for k,((ea,w1),(eb,w2)) in enumerate(zip(LS,LH)): prove('load%d'%k,ea,eb); res['loadw%d'%k]=(w1==w2)
    vol={}
    for r in (0,2,6,7,8,9,10,11):
        s.push(); s.add(RS[r]!=RH[r]); vol[r]=(s.check()==z3.unsat); s.pop()
    return res,vol
sw=words(IS,0x10451c,8); hw=words(IH,0x1c6e60,8)
res,vol=check(sw,hw)
print('PROVED' if all(res.values()) else 'FAILED',res); print('volatile regs equal at tail (True=equal):',vol)
# mutation controls on head: flip one bit of operands in each non-bctr word
bad=0;tot=0
for i in range(7):
    for bit in (0,5,11,16):
        m=list(hw); m[i]^=1<<bit; tot+=1
        try:
            r,_=check(sw,m)
            if all(r.values()): bad+=1; print('MUTANT SURVIVED',i,bit)
        except Exception as e: pass
print('mutants',tot,'survived',bad)
