#!/usr/bin/env python3
"""Sites that load a dispatch-table slot through the table pointer *(ctx+0x4680|0x4684) (GLEngine/GLDriver) - linear tracking per function.
usage: tbl_sites.py IMG OUT.tsv    (fork G Dec 28)"""
import sys,re,bisect,glob,os
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
I=e.Img(sys.argv[1],0); md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
Dm={}
for l in open('/home/sam/g5logs/g181/gle_slot_disp.tsv'):
    t,f,d,b,a=l.rstrip().split('\t'); Dm.setdefault((t,int(d)),[]).append(f)
ins={};TX=[]
for s in I.sects:
    if s[0] in('__text','__textcoal_nt'):
        TX.append((s[1],s[1]+s[2]))
        for p in range(s[1],s[1]+s[2],4):
            for i in md.disasm(bytes(I.mem[p:p+4]),p): ins[p]=i
funcs=sorted((v,n) for n,t,v in I.syms if (t&0xe)==0xe and any(a<=v<b for a,b in TX))
if len(funcs)<1000:
    import emurun
    funcs=[]
    for pf in sorted(glob.glob(os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/*/ppc/part_0*.c'))):
        pass
FA=[f[0] for f in funcs]
def fn(a):
    k=bisect.bisect_right(FA,a)-1; return funcs[k] if k>=0 else ('?',0)
R=re.compile(r'\br(\d+)\b')
TB=set(); out=[]; cur=None
for p in sorted(ins):
    f=fn(p)
    if f!=cur: cur=f; TB=set()
    i=ins[p]; m=i.mnemonic; ops=i.op_str
    mo=re.match(r'r(\d+), (-?\w+)\(r(\d+)\)',ops) if m in('lwz','lwzu') else None
    if mo:
        d,off,b=int(mo.group(1)),int(mo.group(2),0),int(mo.group(3))
        if off in(0x4680,0x4684): TB.add(d); continue
        if b in TB and (off in {k[1] for k in Dm}):
          if any(ins.get(q) is not None and ins[q].mnemonic=='mtctr' and ins[q].op_str=='r%d'%d for q in range(p+4,p+44,4)):
            out.append((p,f[1],off,d,'|'.join(sorted({x for k,v in Dm.items() if k[1]==off for x in v}))[:120]))
        TB.discard(d); continue
    if m=='mr':
        a,b=[int(x) for x in R.findall(ops)]
        (TB.add if b in TB else TB.discard)(a); continue
    if m.startswith(('st','cmp','b','mt')) and not m.startswith('mtlr'): 
        if m.startswith('bl') or m=='bctrl':
            for r in (0,2,3,4,5,6,7,8,9,10,11,12): TB.discard(r)
        continue
    rs=R.findall(ops)
    if rs: TB.discard(int(rs[0]))
with open(sys.argv[2],'w') as f:
    for x in out: f.write('%x\t%s\t%x\t%d\t%s\n'%x)
print(len(out),'sites')
