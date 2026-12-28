#!/usr/bin/env python3
"""G Dec 28: for GLEngine rows, per blr the last (linear, backward) writer of r3 and f1 in stock and head: CALL (bl/bctrl result), ARG (untouched = incoming arg),
or the writing instruction. usage r3_provenance.py ROWS_FILE"""
import sys,re
sys.path.insert(0,'/home/sam/g5logs/g181/emu'); sys.path.insert(0,'.')
import emurun as e
from capstone import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
NOWRITE=('cmp','fcmp','mcrf','mtcr','mtctr','mtlr','mtspr','mtmsr','mtfsf','mtfsb','tw','td','sync','isync','dcb','icb','eieio','cr')
def writes(i,reg):
    m=i.mnemonic.rstrip('.')
    if m in('bl','bla','bctrl','blrl'): return 'CALL'
    if m.startswith('st') or m.startswith(NOWRITE) or m.startswith('b') or m in('nop',): return None
    toks=[t.strip() for t in i.op_str.split(',')]
    if toks and toks[0]==reg: return '%s %s'%(i.mnemonic,i.op_str)
    return None
rows=[l.strip() for l in open(sys.argv[1]) if l.strip()]
F={}
for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/static/GLEngine.tsv'):
    f=l.rstrip('\n').split('\t')
    if len(f)>5 and not l.startswith('#'): F[f[1]]=(int(f[2],16),int(f[3]),int(f[4],16),int(f[5]))
imgs={'stock':e.Img('/home/sam/g5logs/g181/emu/j137/GLEngine_stockcopy',0),'head':e.Img('/home/sam/g5logs/g181/emu/j137/GLEngine_rebuilt',0)}
for n in rows:
    a=F[n]
    for side,(ad,sz,I) in (('stock',(a[0],a[1],imgs['stock'])),('head',(a[2],a[3],imgs['head']))):
        ins=[]
        for p in range(ad,ad+sz,4):
            r=list(md.disasm(bytes(I.mem[p:p+4]),p))
            if len(r)!=1: raise SystemExit('undecodable %x'%p)
            ins.append(r[0])
        out={}
        for k,i in enumerate(ins):
            ex=None
            if i.mnemonic=='blr': ex='blr'
            elif i.mnemonic in('b','ba'):
                try: t=int(i.op_str,16)
                except ValueError: t=None
                if t is not None and not(ad<=t<ad+sz): ex='b->%x'%t
            if ex:
                for reg in('r3','f1'):
                    w='ARG/untouched'
                    for j in range(k-1,-1,-1):
                        x=writes(ins[j],reg)
                        if x: w=x; break
                    out.setdefault(reg,set()).add(w if ex=='blr' else '%s [%s]'%(w,ex))
        print('%-34s %-5s r3<=%s | f1<=%s'%(n,side,sorted(out.get('r3',{'?'})),sorted(out.get('f1',{'?'}))))
