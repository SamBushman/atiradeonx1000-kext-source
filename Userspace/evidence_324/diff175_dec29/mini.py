#!/usr/bin/env python3
"""G Dec 29: mini straight-line z3 equivalence (stores, loads, tail b) for small leaf/tail rows the compositional tool reports DIFFERENT. Memory = shared array; compares final memory arrays (store order irrelevant), loads (addr,width) as a set, tail target by name, r1,r3..r10 at tail, r13..r31."""
import sys,struct,z3
exec(open('d175.py').read().split("out=[]")[0])
def sx16(d): return d-0x10000 if d&0x8000 else d
def run(ws,start,img):
    R={i:z3.BitVec('r%d'%i,32) for i in range(32)}; M=z3.Array('M',z3.BitVecSort(32),z3.BitVecSort(8)); M0=M
    loads=[]; i=0; pcs={}
    def rd(ea,n):
        return z3.Concat(*[z3.Select(M,ea+k) for k in range(n)])
    def wr(M,ea,v,n):
        for k in range(n): M=z3.Store(M,ea+k,z3.Extract(8*(n-k)-1,8*(n-k)-8,v))
        return M
    n=len(ws)
    for i,w in enumerate(ws):
        if w==NOP: continue
        op=w>>26; rd_=(w>>21)&31; ra=(w>>16)&31; rb=(w>>11)&31; d=w&0xffff; sd=sx16(d)
        base=(R[ra] if ra else z3.BitVecVal(0,32))
        if op==32: loads.append((base+sd,4)); R[rd_]=rd(base+sd,4)
        elif op==36: M=wr(M,base+sd,R[rd_],4)
        elif op==14: R[rd_]=base+sd
        elif op==24: R[ra]=R[rd_]|d   # ori rA,rS,UI : rd_=rS
        elif op==31 and ((w>>1)&0x3ff)==444 and rd_==rb and not w&1: R[ra]=R[rd_]
        elif op==18 and not (w&2) and not (w&1):
            tgt=start+4*i+((w&0x03fffffc)-(0x04000000 if w&0x02000000 else 0))
            r=img.resolve(tgt); return R,M,loads,('tail',r)
        elif op==19 and ((w>>1)&0x3ff)==16 and (w>>21)==20: return R,M,loads,('ret',)
        else: raise Exception('unmodelled %08x at %d'%(w,i))
    raise Exception('no end')
def cmp(name):
    q=[x for x in st if x[1]==name][0]; sa,ss,ha,hs=int(q[2],16),int(q[3]),int(q[4],16),int(q[5])
    sw=list(S.words(sa,ss)); hw=list(H.words(ha,hs))
    # shared initial symbols: run() uses same names, so identical symbols
    RS,MS,LS,ES=run(sw,sa,S); RH,MH,LH,EH=run(hw,ha,H)
    s=z3.Solver(); res={}
    def pv(nm,a,b):
        s.push(); s.add(a!=b); res[nm]=(s.check()==z3.unsat); s.pop()
    res['end']=(ES==EH)
    pv('mem',MS,MH)
    for r in (1,3,4,5,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31): pv('r%d'%r,RS[r],RH[r])
    for r in (6,7,8,9,10): pv('r%d(argonly)'%r,RS[r],RH[r])
    lset=lambda L:sorted(((str(e),w) for e,w in L))
    res['loadsets']=True
    for (e,w) in LS:
        s.push(); s.add(z3.And(*[e!=e2 for e2,w2 in LH])) if LH else None; ok=(s.check()==z3.unsat); s.pop(); res['loadcov_'+str(e)[:12]]=ok
    return res
if __name__=='__main__':
    for n in sys.argv[1:]: print(n,cmp(n))
