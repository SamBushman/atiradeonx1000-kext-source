#!/usr/bin/env python3
"""head_value_class.py (G Dec 29): classify, per head function, whether the returned r3 equals the incoming r3 on every return path (value-preserving copy, class b) or can differ (class a).
Uses proof_smt_comp.py's lifter (runc, K=3) on the HEAD function only from a fully symbolic state; for every path ending 'ret' asks z3 whether cond & r3_end != r3_0 is satisfiable (z3 5.5.0 here is 4.x API, timeout 8 s); a 'tail' ending (tail call out of the function) is reported with the callee: the returned value is then the callee's result, which equals the incoming r3 only if that callee returns its first argument (reported TAIL, needs a callee proof).
usage: head_value_class.py CORPUS HEADIMG NM ADDR SIZE NAME"""
import sys,os,z3
sys.path.insert(0,'/home/sam/g5logs/proof_ledger/wt/Tools/userspace')
import proof_smt_comp as C, proof_static as ps
corpus,img,nmf,addr,size,name=sys.argv[1:7]; addr=int(addr,16); size=int(size)
head=ps.Img(img); nm=ps.load_nm(nmf)
ht=head.text[0]; hlo,hhi=ht['addr'],ht['addr']+ht['size']
addrs=sorted({x[0] for x in nm if hlo<=x[0]<hhi}); nxt={addrs[i]:(addrs[i+1] if i+1<len(addrs) else hhi) for i in range(len(addrs))}
hf={}
for ad,ty,n in nm:
    if hlo<=ad<hhi: hf.setdefault(n,ad)
head.set_funcs([(ad,nxt[ad],n) for n,ad in hf.items()])
import proof_arity as pa
C.S.ARITY=(pa.Arity(head,None),pa.Arity(head,None),pa)
ch=C.Canon(img,head)
hw=ps.strip_nops(head.words(addr,size))
R0=[z3.BitVec('r%d'%i,32) for i in range(32)]; CR0=[z3.Bool('cr%d'%i) for i in range(32)]
for f in range(8): CR0[4*f+3]=z3.BoolVal(False)
M0=z3.Array('M0',z3.BitVecSort(32),z3.BitVecSort(8))
h0=C.CState('s',R0,CR0,M0,z3.Bool('ca')); h0.lr=z3.BitVec('lr0',32); h0.ctr=z3.BitVec('ctr0',32)
h0.cond.extend([z3.UGE(C.SP0,C.bv(0x200000)),z3.ULE(C.SP0,C.bv(0xffff0000)),(C.SP0&C.bv(15))==C.bv(0)]); h0.canon=ch; ch.used=False
try: P=C.runc(hw,addr,head,h0,3)
except Exception as ex: print('%s\t%s\tUNSUPPORTED\t%r'%(corpus,name,ex)); sys.exit(0)
res=[]
for st,end in P:
    kind=end[0]
    if kind=='bound': res.append('bound'); continue
    if kind=='ret':
        s=z3.Solver(); s.set('timeout',8000); s.add(*st.cond,st.r[3]!=R0[3]); r=s.check()
        res.append('ret:'+('PRESERVED' if r==z3.unsat else 'CHANGES' if r==z3.sat else 'UNKNOWN'))
    elif kind=='tail': res.append('tail:'+str(end[1]))
    else: res.append(str(end[0]))
import collections
c=collections.Counter(res); v='b-PRESERVED' if set(c)<= {'ret:PRESERVED'} else 'a-CHANGES' if 'ret:CHANGES' in c else 'CHECK'
print('%s\t%s\t%s\t%d paths\t%s'%(corpus,name,v,len(P),dict(c)))
