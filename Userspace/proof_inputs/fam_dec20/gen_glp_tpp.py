#!/usr/bin/env python3
"""gen_glp_tpp.py CLASS (fork F, Dec 20): family spec for open libGLProgrammability rows CLASS__* where arg0 is a TPPStreamCompiler (the object compileNode's spec builds by gcall: InitProcess, TPoolAllocator new/ctor/push, SetGlobalPoolAllocatorPtr, operator_new(0x100) + TPPStreamCompiler C1(1,0) + reset). Params typed from the decompiled decl: pointer-ish (name/decl/body deref) -> GP_NODE (objfill 0x200), else small picks. NOT emulator-verified (no gcall pool allocator there)."""
import os,re,sys
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import famlib
C=sys.argv[1]; CLS=C; W=os.path.expanduser('~/wt_perf_p2/Userspace'); D=famlib.load(W+'/libGLProgrammability/ppc')
rows=[]
for l in open(os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv')):
    c=l.rstrip('\n').split('\t')
    if c[0]=='libGLProgrammability' and c[5] in('NOT-ESTABLISHED','NO-EVIDENCE') and re.match(r'_*'+C+'__',c[1]): rows.append(c)
BOOTV={'Binding':('0x38','__ZN7BindingC1Ev @CM',None),'BindingTable':('0x48','__ZN12BindingTableC1Ej @CM 0x80',None),'TParseContext':None,'TPPStreamCompiler':('0x100','__ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0','TPPStreamCompiler__reset'),'TGenericLinker':('0x88','__ZN14TGenericLinkerC1Ei @CM 0','TGenericLinker__reset')}
BOOT='''  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm %s
  gcall @X4 %s
  gcall @X5 %s @CM'''
BOOT=(BOOT%BOOTV[C] if BOOTV[C][2] else BOOT.rsplit('\n',1)[0]%BOOTV[C][:2]+'') if BOOTV[C] else None
PTRN=re.compile(r'^(node|n|type|t|src|dst|sym|symbol|name|str|string|operand|op|param|params|arg|args|data|ptr|list|table|loc|location|info|out|result|v|value|values)$|(Node|Ptr|Info|Type|Symbol|Sym|List|Table|Operand)$')
out=['# FAMILY spec: libGLProgrammability %s__* (%d open rows), fork F Dec 20 (gen_glp_tpp.py). arg0 = TPPStreamCompiler built by the compileNode bootstrap. NOT emulator-verified; first run per the gcall-bootstrap caveat in glp_compilenode_dec19/fr_glp_compilenode.spec (2 trials with FNFUZZ_GCALLDUMP=1).'%(C,len(rows)),'type GP_NODE 0x200\n  objfill 0 0x200'+('\ntype GP_PC 0x100\n  set 0x0 0\n  ptr 0x14 GP_NODE\n  ptr 0x18 GP_NODE\n  ptr 0x30 GP_NODE\n  ptr 0x34 GP_NODE' if BOOTV[C] is None else '')]
tsv=['#name\tstock_addr\tparams\tstate']
for c in rows:
    n=c[1]; key=n.lstrip('_')
    ps,ty,body=D.get(n,D.get(key,([],{},'')))
    out.append('func %s\n%s\n  arg 0 %s'%(n,BOOT or '','ptr GP_PC' if not BOOT else 'cell @CM'))
    for i,p in enumerate(ps[1:],1):
        d=ty.get(p,'')
        if re.match(r'\s*(float|double)\b',d): continue
        if '*' in d or PTRN.match(p) or famlib.deref(body,p): out.append('  arg %d ptr GP_NODE'%i)
        else: out.append('  arg %d pick 0 1 2 3 4 0x1700'%i)
    tsv.append('\t'.join([n,c[2],','.join(ps),c[5]]))
open('fam_glp_%s.spec'%C,'w').write('\n'.join(out)+'\n'); open('fam_glp_%s.rows.tsv'%C,'w').write('\n'.join(tsv)+'\n')
print(C,len(rows),'rows',sum(1 for c in rows if c[1] in D or c[1].lstrip('_') in D),'with decl')
