#!/usr/bin/env python3
"""gen_cn.py (fork F, Dec 19): glprog TIntermAggregate::compileNode (stock 97bbfca4, 4308 bytes; head3xx7 sbs 528a0, 0x1ca0 bytes) gcall-bootstrap spec, 10 func alternatives.
Real compiler object: gcall bootstrap InitProcess + global pool allocator + operator_new(0x100) + TPPStreamCompiler C1(lang 1,debug 0) + TPPStreamCompiler::reset (creates ParseSymbolTable, FunctionTable, PPStream); arg1 = cell @CM.
Aggregate node = graph (fields: +0 vtable, +4 line, +8.. TType via the REAL TIntermTyped::getType (fnaddr, +0x38), +0x30 operator, +0x38/+0x3c child vector begin/end); vtable +0x0 getLine (fnq),
+0x6c getName (fnqp -> TString-like {+4 -> data+0xc}, length word at data-0xc), +0x3c getTypePointer-like (fnqp -> zero TType), +0x38 real getType."""
V=[ # tag, op, name text, typebits, children, note
 ('a',0xff,'main(',0x2000,0,'unhandled operator (>0xa3): TType::getCompleteString + TPPStreamCompiler::error arm'),
 ('b',1,'main(',0x2000,0,'aggregateOp 1, compiler depth 0: depth+1 then case 1 depth-1'),
 ('c',4,'foo(',0x2000,0,'case 4: no params, ParseFunctionStack set*'),
 ('d',2,'foo(',0x2000,0,'case 2 call, void return type bits 0: AddOperation(label)'),
 ('e',2,'foo(',0x2000|0x80000,0,'case 2 call with return type bits: newReturnValue + gl2 copy temp (TPPStreamCompiler__assignOperands)'),
 ('f',3,'main(',0x2000,0,'function definition, main: setFirstOp 0, queue drain loop, case 3 tail'),
 ('g',3,'foo(',0x2000,0,'function definition, non-main: LastOperationIndex+1'),
 ('h',3,'main(',0x2000|0x80000,0,'function definition main with return type bits: newReturnValue + setReturnVal'),
 ('i',3,'foo(',0x2000|0x80000,0,'function definition non-main with return type bits'),
 ('j',0x25,'foo(',0x2000,1,'case 0x25 with ONE child (operand returned by the child compileNode): UNVERIFIED child object model'),
]
out=['# TIntermAggregate::compileNode gcall-bootstrap spec (fork F, Dec 19). '+__doc__.replace('\n',' ').split('Real compiler')[0].strip(),
     '# Bootstrap (not credited): InitProcess, TPoolAllocator new/ctor/push/SetGlobalPoolAllocatorPtr, operator_new(0x100) + TPPStreamCompiler C1(1,0) + reset. NOT emulator-verified (the emulator has no gcall/pool allocator). First: 2 trials with FNFUZZ_GCALLDUMP=1.',
     'type CNREP 0x400','  set 0x4 0x3f0','type CNTYP 0x80','type CNOPD 0x40','type CNOPDV 0x100','type CNCHV 0x100','  fnqp 0xc 3 CNOPD','type CNCH 0x40','  ptr 0x0 CNCHV','type CNCHA 0x40 share','  ptr 0x0 CNCH']
for tag,op,nm,tb,nch,note in V:
    s='_'+tag
    out+=['type CNSTR%s 0x40'%s,'  set 0x0 %d'%len(nm),'  set 0x4 0x3f','  str 0xc %s'%nm,
          'type CNNAME%s 0x10'%s,'  ptr 0x4 CNSTR%s 100 +0xc'%s,
          'type CNV%s 0x100'%s,'  fnq 0x0 0 0x50001','  fnaddr 0x38 TIntermTyped__getType','  fnqp 0x3c 1 CNTYP','  fnqp 0x6c 2 CNNAME%s'%s]
    out+=['type CNAGG%s 0x80'%s,'  ptr 0x0 CNV%s'%s,'  set 0x4 0x10','  set 0x2c 0x%x'%tb,'  set 0x30 0x%x'%op]
    if nch: out+=['  ptr 0x38 CNCHA','  ptr 0x3c CNCHA 100 +0x4']
out+=['']
for tag,op,nm,tb,nch,note in V:
    out+=['# variant %s: %s'%(tag,note),'func __ZN16TIntermAggregate11compileNodeEP17TPPStreamCompiler',
          '  gcall @IP InitProcess','  gcall @PA __Znwm 0x34','  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10','  gcall @X2 TPoolAllocator__push @PA','  gcall @X3 SetGlobalPoolAllocatorPtr @PA',
          '  gcall @CM __Znwm 0x100','  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0','  gcall @X5 TPPStreamCompiler__reset @CM',
          '  arg 0 ptr CNAGG_%s'%tag,'  arg 1 cell @CM','  arg 2 pick 0','  arg 3 pick 0','  arg 4 pick 0','  arg 5 pick 0']
open('fr_glp_compilenode.spec','w').write('\n'.join(out)+'\n')
# helpers (head3xx7 sbs offsets from nm_glprog_sbs.txt) + target row
H=[(901,'__Znwm','97c17268','21f0',144,'p','p'),(902,'__ZN14TPoolAllocatorC1Ebii','97b9ffb8','27370',4,'pbii','v'),(903,'TPoolAllocator__push','97ba0120','27700',136,'p','v'),
   (904,'SetGlobalPoolAllocatorPtr','97b9ff74','27420',32,'p','v'),(905,'InitProcess','97b85490','d1b0',36,'-','i'),
   (916,'__ZN17TPPStreamCompilerC1E11EShLanguagei','97bc96b4','5e450',304,'pii','v'),(917,'TPPStreamCompiler__reset','97bc9e00','625d0',324,'p','v'),(918,'TIntermTyped__getType','97c31e34','c3d90',192,'pn','v')]
open('helpers_cn_h3xx7.tsv','w').write(''.join('%d\t%s\t%s\t%s\t%d\t%s\t%s\t-\n'%h for h in H))
open('led_glp_compilenode.tsv','w').write('9130\t__ZN16TIntermAggregate11compileNodeEP17TPPStreamCompiler\t97bbfca4\t528a0\t7328\tppnnnn\ti\t-\n')
cm='HELPERS=$HOME/rung3/fnf_F/d_solver/specs/helpers_cn_h3xx7.tsv FNFUZZ_GCALL_REALHEAP=1 FNFUZZ_GMHEAP_KB=4096 FNFUZZ_ARENA_KB=8192 FNFUZZ_BIN=~/rung3/g181_g1/fnfuzz_stubfn_cov16 sh ~/rung3/fnf_F/d_solver/specs/solver_run_gcall_h3xx7.sh __ZN16TIntermAggregate11compileNodeEP17TPPStreamCompiler imp fr_glp_compilenode.spec - 20 %s'
open('cn_cmds_head3xx7.tsv','w').write(''.join('__ZN16TIntermAggregate11compileNodeEP17TPPStreamCompiler\t97bbfca4\timp\t__ZN16TIntermAggregate11compileNodeEP17TPPStreamCompiler\t%s\tcompileNode %s\n'%(cm%m,m) for m in ('real','sc','rot')))
