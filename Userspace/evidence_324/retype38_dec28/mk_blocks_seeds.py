#!/usr/bin/env python3
"""mk_blocks.py LEDGER OUT: true-extent stock block leaders per ledger row (id TAB comma-separated hex addresses): entry + every reachable branch target + fall-through after a conditional branch/call, by recursive descent over the stock image (GLDriver)."""
import sys,re
sys.path.insert(0,'/home/sam/g5logs/g181/emu'); sys.path.insert(0,'/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/retdef_dec28')
import emurun as e, retdef as R
from capstone import *
I=e.Img('/home/sam/g5logs/g181/emu/j137/GLEngine_stockcopy',0); md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
out=[]
EXTRA={}
import os
if len(sys.argv)>3:
    for l in open(sys.argv[3]):
        q=l.rstrip('\n').split('\t')
        if len(q)>=2 and not l.startswith('#'): EXTRA[q[0]]=q[1].split(',')
for l in open(sys.argv[1]):
    if l.startswith('#') or not l.strip(): continue
    q=l.rstrip('\n').split('\t'); id_,name,sa,sz=q[0],q[1],int(q[2],16),int(q[4])
    end=sa+sz; ins={}
    for p in range(sa,end,4):
        r=list(md.disasm(bytes(I.mem[p:p+4]),p)); ins[p]=r[0] if r else None
    seeds=[int(x,16) for x in EXTRA.get(id_,[])]
    lead={sa}|set(seeds); seen=set(); work=[sa]+seeds
    while work:
        p=work.pop()
        while p in ins and p not in seen:
            seen.add(p); i=ins[p]
            if i is None: break
            m=i.mnemonic
            if R.is_ret(i):
                if m=='blr': break
                lead.add(p+4); p+=4; continue
            t=R.target(i)
            if R.is_call(i,p):
                if t==p+4: p+=4; continue
                p+=4; lead.add(p); continue
            if m[0]=='b':
                if m.endswith('ctr'): break
                if t is not None and sa<=t<end: lead.add(t); work.append(t)
                if m in('b','ba'): break
                lead.add(p+4); p+=4; continue
            p+=4
    out.append('%s\t%s'%(id_,','.join('%x'%x for x in sorted(x for x in lead if x in seen or x==sa))))
open(sys.argv[2],'w').write('\n'.join(out)+'\n'); print(len(out),'rows')
