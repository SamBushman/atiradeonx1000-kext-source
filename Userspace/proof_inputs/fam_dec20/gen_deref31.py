#!/usr/bin/env python3
"""gen_deref31.py (fork F, Dec 20): specs + 'p'-typed signatures for the 31 GLEngine rows held by the deref gate (deref_hold.tsv): stock dereferences an arg the credited run ledger typed non-pointer. Per row: sig letters p (pointer: the decl/body/name says dereferenced, plus arg0 glContext), i (int), f/d (declared FP width); the dereferenced arg gets a REAL arena object: a record (listRecord/recordedArgs/u/v: 0x200 words picked from GL enum-like values + float-range filler), a vertex cursor/array (0x200 randfill), or a generic node (0x100 objfill). ctx = EX_CTX-like list ctx (state OK, +0x4a10 negative). Run WITHOUT FNFUZZ_LISTCTX."""
import os,re,sys
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import famlib
W=os.path.expanduser('~/wt_perf_p2/Userspace'); D=famlib.load(W+'/GLEngine/ppc')
rows=[l.rstrip('\n').split('\t') for l in open(os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/proof_inputs/deref_hold.tsv'))]
led={}
for l in open(os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv')):
    c=l.rstrip('\n').split('\t')
    if c[0]=='GLEngine': led[c[1]]=c
base=open(W+'/proof_inputs/fam_dec20/fam_gleng_compexec.spec').read()
shared=base.split('type CX_CTXA ')[0]; shared=re.sub(r'(?m)^# .*\n','',shared)
ctx=re.search(r'type CX_CTXA .*?(?=type CX_CTXB )',base,re.S).group(0).replace('CX_CTXA','D_CTX').replace('  u8 0x4df8 1 1','  u8 0x4df8 0 1').replace('u16 0x4a10 0 65535','u16 0x4a10 0x8000 0xffff')
out=['# Specs for the 31 deref-held GLEngine rows (fork F Dec 20, gen_deref31.py). RUN WITHOUT FNFUZZ_LISTCTX. The dereferenced arg is a real arena object. Not emulator-verified.',shared,ctx,
'type D_ENUMS 0x20\n  pick 0x0 0 1 2 3 4 0x1700 0x4000 0x1200\n',
'type D_REC 0x200\n  pick 0x0 0 1 2 3 4 0x1700 0x4000 0x1200\n  pick 0x4 0 1 2 3 4 0x1201 0x1700 0x2300\n  pick 0x8 0 1 2 3 4 0xde1 0x1700 0x4001\n  pick 0xc 0 1 2 4 0x1700 0xde1\n  randfill 0x10 0x1f0 0x40000000\n',
'type D_VTX 0x400\n  randfill 0 0x400 0x40000000\n','type D_NODE 0x200\n  objfill 0 0x200\n']
tsv=['#name\tret\tsig\tstock_addr\tpointer_params']
for r in rows:
    n=r[1]; 
    if n not in D: continue
    ps,ty,body=D[n]; dp=[p for p in ps if famlib.deref(body,p) and p!='glContext' or (p=='glContext' and ps.index(p)==0 and False)]
    sig=''; args=[]
    for i,p in enumerate(ps):
        if re.match(r'(unused|forwarded)FloatArg\d+$',p): continue   # decompiler artefact of live FP registers, not a declared parameter
        d=ty.get(p,''); fp=re.match(r'\s*(float|double)\b',d)
        if fp: sig+= 'f' if d.strip().startswith('float') else 'd'; continue
        if i==0 and p=='glContext': sig+='p'; args.append('  arg 0 ptr D_CTX'); continue
        if p in dp or p in ('glContext','u','v'):
            sig+='p'; t='D_REC' if re.search(r'(record|Record|recordedArgs)',p) else 'D_VTX' if re.search(r'(vertexCursor|dst|src|coefficients|derivatives|u$|v$|points|mapData)',p) else 'D_NODE'
            args.append('  arg %d ptr %s'%(i,t))
        else: sig+='i'; args.append('  arg %d pick 0 1 2 3 4 0x1700 0x1701'%i)
    for k in range(2):
        out.append('func %s'%n); out.extend(args)
    c=led.get(n,[]); tsv.append('\t'.join([n,'v',sig,c[2] if len(c)>2 else '?',','.join(dp)]))
open('fam_deref31.spec','w').write('\n'.join(out)+'\n'); open('fam_deref31.rows.tsv','w').write('\n'.join(tsv)+'\n')
print(len(tsv)-1,'rows')
