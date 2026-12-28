#!/usr/bin/env python3
"""G Dec 28: family func blocks for the _gl* rows of the 216 pc-retype list that no F family spec covers (_Exec -> EX_CTX{A,B}a, _Comp/_CompExec -> CX_CTX{A,B}). usage gen46.py OUT ROWSFILE"""
import sys,re
F='/home/sam/g5logs/proof_ledger/h7/fam2/'
def head(f):
    o=[]
    for l in open(F+f).read().split('\n'):
        if l.startswith('func '): break
        o.append(l)
    return o
cx=head('fam_gleng_compexec.spec')
base=[]
for l in open('/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/gleng_f277_cov_specs_dec28/baseline_famF27.spec').read().split('\n'):
    if l.startswith('func '): break
    base.append(l)
# CX_CTXA/B types from the compexec header
i=[k for k,l in enumerate(cx) if l.startswith('type CX_CTXA')][0]
cxt=cx[i:]
# keep only the CX_CTX types in cxt (up to the end of header)
exh=cxt
cx=base
led=[l.rstrip('\n').split('\t') for l in open(sys.argv[2]) if not l.startswith('#')]
sig={l[1]:l[5] for l in led}
out=cx+exh
for n,s in sig.items():
    ctxs=['EX_CTXAa','EX_CTXBa'] if n.endswith('_Exec') and not n.endswith('CompExec') else ['CX_CTXA','CX_CTXB']
    for c in ctxs:
        out.append('func '+n); out.append('  arg 0 ptr '+c)
        for k,ch in enumerate(s[1:]):
            if ch=='p': out.append('  arg %d ptr CX_DATA'%(k+1))
            else: out.append('  arg %d pick 0 1 2 3 4 0x1700 0x1701'%(k+1))
open(sys.argv[1],'w').write('\n'.join(out)+'\n')
