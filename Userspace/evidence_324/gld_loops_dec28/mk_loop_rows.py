#!/usr/bin/env python3
"""mk_gld_rows.py: ledger rows (id name stock head size pc ret) for the 78 GLDriver leaf rows of H's group 1 (no ledger row/no run, shape leaf). pc from the corpus declaration (sigdecl) when it has a declaration, else inferred from stock register use; ret from ret_need_exact2 (i/d definite or iu/du -> i/d, '-' -> v)."""
import csv,sys,re
sys.path.insert(0,'/home/sam/g5logs/proof_ledger/wt/Tools/userspace'); sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import sigdecl, emurun as e
from capstone import *
REPO='/home/sam/g5logs/proof_ledger/wt'
rows=list(csv.reader(open(REPO+'/Userspace/PROOF_LEDGER.tsv'),delimiter='\t'))[1:]
leaf=[r for r in rows if r[0]=='GLDriver' and r[5] in('NO-EVIDENCE','NOT-ESTABLISHED') and not r[6] and not r[8] and r[4]=='loops']
ds=sigdecl.decl_sigs(REPO,'GLDriver')
need={}
for l in open('../retdef_dec28/ret_need_exact2.tsv'):
    q=l.rstrip('\n').split('\t')
    if not l.startswith('#'): need[(q[0],q[1])]=q[6]
I=e.Img('/home/sam/g5logs/g181/emu/gld/stock_gld',0)
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
def infer(a,sz):
    """arg registers r3..r10 read before written (linear), f1..f8 likewise; p if used as load/store base."""
    wr=set(); rd={}; base=set(); fw=set(); fr=set()
    for p in range(a,a+sz,4):
        for i in md.disasm(bytes(I.mem[p:p+4]),p):
            m=i.mnemonic; toks=[t.strip() for t in i.op_str.split(',')]
            regs=re.findall(r'\b(r\d+|f\d+)\b',i.op_str)
            isst=m.startswith('st') or m.startswith(('cmp','fcmp','mt','b','tw'))
            dst=None if isst else (toks[0] if toks and re.match(r'^[rf]\d+$',toks[0]) else None)
            srcs=[r for r in regs if r!=dst] if dst else regs
            for r in srcs:
                if r not in wr and r[0]=='r' and 3<=int(r[1:])<=10: rd.setdefault(r,p)
                if r not in fw and r[0]=='f' and 1<=int(r[1:])<=8: fr.add(r)
            mm=re.search(r'\((r\d+)\)',i.op_str)
            if mm and mm.group(1) not in wr: base.add(mm.group(1))
            if dst: (wr if dst[0]=='r' else fw).add(dst)
            if m in('bl','bctrl'): wr|={'r%d'%k for k in range(3,13)}
    n=max([int(r[1:])-2 for r in rd]+[0])
    pc=''.join('p' if 'r%d'%(3+k) in base else 'i' for k in range(n))
    fl=max([int(r[1:]) for r in fr]+[0])
    return pc+'d'*fl
out=['#anchor\t_gldAllocVertexBuffer\t1b1e0\t1b090']; k=0; skipped=[]
for r in leaf:
    name=r[1]; sa=int(r[2],16); sz=int(r[3]); ha=r[11]
    if ha in('0x0','','0'): skipped.append(name); continue
    d=ds.get(name)
    pc=d if (d is not None and d!='') else infer(sa,sz)
    pc=pc or 'p'    # fnfuzz needs at least one arg letter
    nd=need.get(('GLDriver',name),'-')
    ret={'i':'i','iu':'i','d':'d','du':'d','-':'v'}.get(nd,'v')
    k+=1; out.append('\t'.join([str(43100+k),name,'%x'%sa,'%x'%int(ha,16),str(sz),pc,ret]))
open('../gld_loops_dec28/ledger_gld_loops.tsv','w').write('\n'.join(out)+'\n')
print(len(out)-1,'rows; skipped (no head):',skipped)
