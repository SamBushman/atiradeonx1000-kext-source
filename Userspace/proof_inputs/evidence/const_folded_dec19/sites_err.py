import sys,os
sys.path.insert(0,os.path.expanduser('~/g5logs/proof_ledger/cfsrc')); sys.path.insert(0,os.path.expanduser('~/atiradeonx1000-kext-source/Tools/userspace')); sys.path.insert(0,'Tools/userspace')
import callflow as C
rows=[l.rstrip('\n').split('\t') for l in open(C.LEDGER)][1:]
lnames={}
for r in rows:
    if r[0]=='libGLProgrammability':
        try: lnames[int(r[2],16)]=C.canon(r[1])
        except Exception: pass
S=C.Img(C.IMG+C.CORP['libGLProgrammability'][0],True,lnames); H=C.Img(C.IMG+C.CORP['libGLProgrammability'][1],False)
def sres(t):
    if t in S.imp_stub: return ('fn',C.canon(S.imp_stub[t]))
    n=S.addr2name.get(t); return ('fn',C.canon(n)) if n else ('unk','stock@%x'%t)
def hres(t):
    if t in H.imp_stub: return ('fn',C.canon(H.imp_stub[t]))
    n=H.addr2name.get(t); return ('fn',C.canon(n)) if n else ('unk','head@%x'%t)
sa=int(sys.argv[4],16) if len(sys.argv)>4 else 0x97b9a7c4; ha=int(sys.argv[1],16); ssz=int(sys.argv[2]); hsz=int(sys.argv[3],0)
for tag,img,lo,sz,res in (('stock',S,sa,ssz,sres),('head',H,ha,hsz,hres)):
    A=C.Analyzer(img,res); r=A.run(lo,lo+sz)
    print('==',tag,hex(lo),sz,'dec',A.dec)
    for s in sorted(r if isinstance(r,list) else getattr(A,'sites',[]),key=lambda s:s.addr):
        print('%x'%s.addr,s.callee,'TAIL' if s.tail else '')
import re
AS=C.Analyzer(S,sres); Sa=AS.run(sa,sa+ssz); AH=C.Analyzer(H,hres); Ha=AH.run(ha,ha+hsz)
for site in Sa+Ha:
    c=site.callee
    if c[0]=='fn': site.callee=('fn',re.sub(r'_(?:[0-9a-f]{8}|[0-9a-f]{5,6})$','',c[1]).replace('$LDBLStub',''))
v,det=C.pair_function(Sa,Ha,AS.stores,AH.stores)
print('VERDICT',v)
for d in det: print(d)
