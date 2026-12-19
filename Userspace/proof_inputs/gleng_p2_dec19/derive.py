#!/usr/bin/env python3
"""derive.py TEMPLATE ENTRY LEADERFILE PNAMES OUT.json (fork F Dec 19): per pname, greedy cover of the leaders by (target, param tuple) candidates under the emulator; writes {pname: [[T,P0,P1,P2,P3],..]} + the union. Template placeholders {B}{E}{T}{N}{P0}..{P3}."""
import os,sys,json,itertools
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import emu_cov as E
tpl=open(sys.argv[1]).read(); entry=int(sys.argv[2],16)
L=set(int(x,16) for x in open(sys.argv[3]).read().split(',')); pn=sys.argv[4].split(',')
INT=[0,1,2,3,4,0x200,0x201,0x202,0x203,0x204,0x205,0x206,0x207,0x1906,0x1909,0x8049,0x884e,0x85bd,0x85be,0x85bf,0xffffffff,0xfffffffe,0x7fffffff,0x80000000,0x2600,0x2601,0x2700,0x2701,0x2702,0x2703,0x2900,0x2901,0x812f,0x812d,0x8370,0x1234,0x1907,0x1902,0x8072,0x80bf,0x881b,0x8364,0x84f5,0x8c40,0x8c41,0x8051,0x3f800000,0x40000000,0xbf800000,0x3f000000,0x42c80000,0x461c4000,0x2a,0x1e,0x20]
import struct
F=lambda x:struct.unpack('>I',struct.pack('>f',x))[0]
INT=INT+[F(x) for x in (-100.0,8.0,0.1,0.8,16.0,30.0,float('inf'),-float('inf'),float('nan'),8388608.0,-8388608.0,1e10,-1e10,1.5,-0.5,0.0,-0.0)]+[F(float(v)) for v in list(INT) if 0<v<0x10000]
INT=list(dict.fromkeys(INT))
SM=[0,0xfffffffe,0x7fffffff,0x3f800000,0xbf800000,0x40000000]
TG=[0xde1,0xde0,0x806f,0x84f5,0x8513,0x85b3]
h=lambda v:'0x%x'%v
def run(N,T,P,B=0xffff0000,Ev=0):
    t=tpl
    for k,v in dict(B=h(B),E=h(Ev),T=h(T),N=h(N),P0=h(P[0]),P1=h(P[1]),P2=h(P[2]),P3=h(P[3])).items(): t=t.replace('{%s}'%k,v)
    r,ret,cov=E.run(t,entry,'dv')
    return cov&L,ret
res={}; union=set()
for N in pn:
    N=int(N,16); cands=[]
    if N==0x1004:
        cands=[(0xde1,(a,b,c,d)) for a in INT[:24]+[F(x) for x in (-1.0,2.0,0.5,100.0,float('nan'),1e10)] for b in SM for c in SM for d in SM]
    else: cands=[(T,(a,0,0,0)) for T in TG for a in INT]
    got={}; 
    for T,P in cands:
        c,ret=run(N,T,P)
        if c: got[(T,P)]=c
    # greedy cover
    chosen=[]; cov=set(); rest=dict(got)
    while rest:
        k=max(rest,key=lambda k:len(rest[k]-cov))
        if not rest[k]-cov: break
        chosen.append(k); cov|=rest[k]; rest.pop(k)
    res['0x%x'%N]=[[h(T)]+[h(x) for x in P] for T,P in chosen]; union|=cov
    print('0x%x'%N,len(chosen),'tuples',len(cov),'leaders',flush=True)
# in-begin / error variants
for B,Ev in ((0,0),(0,0x502),(0xffff0000,0x502)):
    c,_=run(0x2800,0xde1,(0x2601,0,0,0),B,Ev); union|=c
print('union',len(union),'/',len(L)); print('UNHIT',' '.join('%x'%a for a in sorted(L-union)))
json.dump(res,open(sys.argv[5],'w'),indent=0)
