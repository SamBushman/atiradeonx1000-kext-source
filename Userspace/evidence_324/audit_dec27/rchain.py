#!/usr/bin/env python3
"""Recursive consumer-chain resolver. usage: rchain.py CORP rows.json   (rows=[[corp,name],..])
tail-in / returned callers recurse into the CONTAINING function (ledger-address bounds). No exception swallowing."""
import sys,json,struct,collections,bisect
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e, r3flow
IM={'GLEngine':'j137/GLEngine_stockcopy','GLDriver':'gld/stock_gld','libGL':'lgl/stock_libGL','GA':'stk/ga_ATIRadeonX1000GA','VA':'stk/va_ATIRadeonX1000VADriver','libGLProgrammability':'stk/libGLProgrammability.dylib'}
corp=sys.argv[1]; rows=json.load(open(sys.argv[2]))
I=e.Img(IM[corp],0)
fn=[]
for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv'):
    p=l.split('\t')
    if p[0]==corp and p[2].startswith('0x'): fn.append((int(p[2],16),p[1]))
fn.sort(); addr_of={n:a for a,n in fn}
def cont(a):
    i=bisect.bisect(fn,(a,'~'))-1; return fn[i]
secs=[]
for s in I.sects:
    if s[0] in('__text','__textcoal_nt'):
        lo=int(s[1],16) if isinstance(s[1],str) else s[1]; sz=int(s[2],16) if isinstance(s[2],str) else s[2]
        if sz: ws=struct.unpack('>%dI'%(sz//4),bytes(I.mem[lo:lo+(sz//4)*4])); secs.append((lo,sz,ws,r3flow.build_tg(ws,lo)))
W=collections.Counter()
for s in I.sects:
    if s[0] in('__text','__textcoal_nt','__picsymbolstub1','__picsymbol_stub','__symbol_stub1','__bss','__common'): continue
    sa=int(s[1],16) if isinstance(s[1],str) else s[1]; sz=int(s[2],16) if isinstance(s[2],str) else s[2]
    b=bytes(I.mem[sa:sa+sz]); assert len(b)==sz
    for k in range(0,sz-3,4): W[struct.unpack('>I',b[k:k+4])[0]]+=1
memo={}
def res(a,stack=()):
    if a in memo: return memo[a]
    if a in stack: return {'LOOP'}
    out=set(); ncall=0
    for lo,sz,ws,tg in secs:
        for k,m in tg.get(a,[]):
            ncall+=1; ca,cn=cont(lo+4*k)
            if m=='b': out|={'via:'+cn+'>'+x for x in res(ca,stack+(a,))}; continue
            R=r3flow.classify(ws,lo,k,maxn=3000)
            if 'READ' in R: out.add('READ@'+hex(lo+4*k)+' in '+cn)
            elif R&{'CALL-LIVE','invalid'}: out.add('CALL-LIVE@'+hex(lo+4*k)+' in '+cn)
            elif R&{'returned','tail-jump','indirect-jump','window-end'}: out|={'via:'+cn+'>'+x for x in res(ca,stack+(a,))}
            else: out.add('ok-overwritten')
    if ncall==0: out.add('SLOT-ONLY' if W.get(a,0) else 'NO-REFS')
    memo[a]=out; return out
for r in rows:
    a=int(r[1],16) if r[1].startswith("0x") else addr_of[r[1]]; o=res(a)
    bad=[x for x in o if 'READ@' in x or 'CALL-LIVE' in x or 'NO-REFS' in x or 'LOOP' in x]
    print(r[1],"INCLUSIVE" if not bad else "NEEDS-LOOK",sep="\t")
    for x in sorted(bad): print("   BAD",x)
    if len(sys.argv)>3 and sys.argv[3]=="-v":
        for x in sorted(o): print("   CHAIN",x)
