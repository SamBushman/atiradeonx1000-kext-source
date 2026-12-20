# TIntermAggregate::compileNode gcall-bootstrap spec (fork F, Dec 19). gen_cn.py (fork F, Dec 19): glprog TIntermAggregate::compileNode (stock 97bbfca4, 4308 bytes; head3xx7 sbs 528a0, 0x1ca0 bytes) gcall-bootstrap spec, 10 func alternatives.
# Bootstrap (not credited): InitProcess, TPoolAllocator new/ctor/push/SetGlobalPoolAllocatorPtr, operator_new(0x100) + TPPStreamCompiler C1(1,0) + reset. NOT emulator-verified (the emulator has no gcall/pool allocator). First: 2 trials with FNFUZZ_GCALLDUMP=1.
type CNREP 0x400
  set 0x4 0x3f0
type CNTYP 0x80
type CNOPD 0x40
type CNOPDV 0x100
type CNCHV 0x100
  fnqp 0xc 3 CNOPD
type CNCH 0x40
  ptr 0x0 CNCHV
type CNCHA 0x40 share
  ptr 0x0 CNCH
type CNSTR_a 0x40
  set 0x0 5
  set 0x4 0x3f
  str 0xc main(
type CNNAME_a 0x10
  ptr 0x4 CNSTR_a 100 +0xc
type CNV_a 0x100
  fnq 0x0 0 0x50001
  fnaddr 0x38 TIntermTyped__getType
  fnqp 0x3c 1 CNTYP
  fnqp 0x6c 2 CNNAME_a
type CNAGG_a 0x80
  ptr 0x0 CNV_a
  set 0x4 0x10
  set 0x2c 0x2000
  set 0x30 0xff
type CNSTR_b 0x40
  set 0x0 5
  set 0x4 0x3f
  str 0xc main(
type CNNAME_b 0x10
  ptr 0x4 CNSTR_b 100 +0xc
type CNV_b 0x100
  fnq 0x0 0 0x50001
  fnaddr 0x38 TIntermTyped__getType
  fnqp 0x3c 1 CNTYP
  fnqp 0x6c 2 CNNAME_b
type CNAGG_b 0x80
  ptr 0x0 CNV_b
  set 0x4 0x10
  set 0x2c 0x2000
  set 0x30 0x1
type CNSTR_c 0x40
  set 0x0 4
  set 0x4 0x3f
  str 0xc foo(
type CNNAME_c 0x10
  ptr 0x4 CNSTR_c 100 +0xc
type CNV_c 0x100
  fnq 0x0 0 0x50001
  fnaddr 0x38 TIntermTyped__getType
  fnqp 0x3c 1 CNTYP
  fnqp 0x6c 2 CNNAME_c
type CNAGG_c 0x80
  ptr 0x0 CNV_c
  set 0x4 0x10
  set 0x2c 0x2000
  set 0x30 0x4
type CNSTR_d 0x40
  set 0x0 4
  set 0x4 0x3f
  str 0xc foo(
type CNNAME_d 0x10
  ptr 0x4 CNSTR_d 100 +0xc
type CNV_d 0x100
  fnq 0x0 0 0x50001
  fnaddr 0x38 TIntermTyped__getType
  fnqp 0x3c 1 CNTYP
  fnqp 0x6c 2 CNNAME_d
type CNAGG_d 0x80
  ptr 0x0 CNV_d
  set 0x4 0x10
  set 0x2c 0x2000
  set 0x30 0x2
type CNSTR_e 0x40
  set 0x0 4
  set 0x4 0x3f
  str 0xc foo(
type CNNAME_e 0x10
  ptr 0x4 CNSTR_e 100 +0xc
type CNV_e 0x100
  fnq 0x0 0 0x50001
  fnaddr 0x38 TIntermTyped__getType
  fnqp 0x3c 1 CNTYP
  fnqp 0x6c 2 CNNAME_e
type CNAGG_e 0x80
  ptr 0x0 CNV_e
  set 0x4 0x10
  set 0x2c 0x82000
  set 0x30 0x2
type CNSTR_f 0x40
  set 0x0 5
  set 0x4 0x3f
  str 0xc main(
type CNNAME_f 0x10
  ptr 0x4 CNSTR_f 100 +0xc
type CNV_f 0x100
  fnq 0x0 0 0x50001
  fnaddr 0x38 TIntermTyped__getType
  fnqp 0x3c 1 CNTYP
  fnqp 0x6c 2 CNNAME_f
type CNAGG_f 0x80
  ptr 0x0 CNV_f
  set 0x4 0x10
  set 0x2c 0x2000
  set 0x30 0x3
type CNSTR_g 0x40
  set 0x0 4
  set 0x4 0x3f
  str 0xc foo(
type CNNAME_g 0x10
  ptr 0x4 CNSTR_g 100 +0xc
type CNV_g 0x100
  fnq 0x0 0 0x50001
  fnaddr 0x38 TIntermTyped__getType
  fnqp 0x3c 1 CNTYP
  fnqp 0x6c 2 CNNAME_g
type CNAGG_g 0x80
  ptr 0x0 CNV_g
  set 0x4 0x10
  set 0x2c 0x2000
  set 0x30 0x3
type CNSTR_h 0x40
  set 0x0 5
  set 0x4 0x3f
  str 0xc main(
type CNNAME_h 0x10
  ptr 0x4 CNSTR_h 100 +0xc
type CNV_h 0x100
  fnq 0x0 0 0x50001
  fnaddr 0x38 TIntermTyped__getType
  fnqp 0x3c 1 CNTYP
  fnqp 0x6c 2 CNNAME_h
type CNAGG_h 0x80
  ptr 0x0 CNV_h
  set 0x4 0x10
  set 0x2c 0x82000
  set 0x30 0x3
type CNSTR_i 0x40
  set 0x0 4
  set 0x4 0x3f
  str 0xc foo(
type CNNAME_i 0x10
  ptr 0x4 CNSTR_i 100 +0xc
type CNV_i 0x100
  fnq 0x0 0 0x50001
  fnaddr 0x38 TIntermTyped__getType
  fnqp 0x3c 1 CNTYP
  fnqp 0x6c 2 CNNAME_i
type CNAGG_i 0x80
  ptr 0x0 CNV_i
  set 0x4 0x10
  set 0x2c 0x82000
  set 0x30 0x3
type CNSTR_j 0x40
  set 0x0 4
  set 0x4 0x3f
  str 0xc foo(
type CNNAME_j 0x10
  ptr 0x4 CNSTR_j 100 +0xc
type CNV_j 0x100
  fnq 0x0 0 0x50001
  fnaddr 0x38 TIntermTyped__getType
  fnqp 0x3c 1 CNTYP
  fnqp 0x6c 2 CNNAME_j
type CNAGG_j 0x80
  ptr 0x0 CNV_j
  set 0x4 0x10
  set 0x2c 0x2000
  set 0x30 0x25
  ptr 0x38 CNCHA
  ptr 0x3c CNCHA 100 +0x4

# variant a: unhandled operator (>0xa3): TType::getCompleteString + TPPStreamCompiler::error arm
func __ZN16TIntermAggregate11compileNodeEP17TPPStreamCompiler
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 ptr CNAGG_a
  arg 1 cell @CM
  arg 2 pick 0
  arg 3 pick 0
  arg 4 pick 0
  arg 5 pick 0
# variant b: aggregateOp 1, compiler depth 0: depth+1 then case 1 depth-1
func __ZN16TIntermAggregate11compileNodeEP17TPPStreamCompiler
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 ptr CNAGG_b
  arg 1 cell @CM
  arg 2 pick 0
  arg 3 pick 0
  arg 4 pick 0
  arg 5 pick 0
# variant c: case 4: no params, ParseFunctionStack set*
func __ZN16TIntermAggregate11compileNodeEP17TPPStreamCompiler
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 ptr CNAGG_c
  arg 1 cell @CM
  arg 2 pick 0
  arg 3 pick 0
  arg 4 pick 0
  arg 5 pick 0
# variant d: case 2 call, void return type bits 0: AddOperation(label)
func __ZN16TIntermAggregate11compileNodeEP17TPPStreamCompiler
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 ptr CNAGG_d
  arg 1 cell @CM
  arg 2 pick 0
  arg 3 pick 0
  arg 4 pick 0
  arg 5 pick 0
# variant e: case 2 call with return type bits: newReturnValue + gl2 copy temp (TPPStreamCompiler__assignOperands)
func __ZN16TIntermAggregate11compileNodeEP17TPPStreamCompiler
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 ptr CNAGG_e
  arg 1 cell @CM
  arg 2 pick 0
  arg 3 pick 0
  arg 4 pick 0
  arg 5 pick 0
# variant f: function definition, main: setFirstOp 0, queue drain loop, case 3 tail
func __ZN16TIntermAggregate11compileNodeEP17TPPStreamCompiler
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 ptr CNAGG_f
  arg 1 cell @CM
  arg 2 pick 0
  arg 3 pick 0
  arg 4 pick 0
  arg 5 pick 0
# variant g: function definition, non-main: LastOperationIndex+1
func __ZN16TIntermAggregate11compileNodeEP17TPPStreamCompiler
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 ptr CNAGG_g
  arg 1 cell @CM
  arg 2 pick 0
  arg 3 pick 0
  arg 4 pick 0
  arg 5 pick 0
# variant h: function definition main with return type bits: newReturnValue + setReturnVal
func __ZN16TIntermAggregate11compileNodeEP17TPPStreamCompiler
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 ptr CNAGG_h
  arg 1 cell @CM
  arg 2 pick 0
  arg 3 pick 0
  arg 4 pick 0
  arg 5 pick 0
# variant i: function definition non-main with return type bits
func __ZN16TIntermAggregate11compileNodeEP17TPPStreamCompiler
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 ptr CNAGG_i
  arg 1 cell @CM
  arg 2 pick 0
  arg 3 pick 0
  arg 4 pick 0
  arg 5 pick 0
# variant j: case 0x25 with ONE child (operand returned by the child compileNode): UNVERIFIED child object model
func __ZN16TIntermAggregate11compileNodeEP17TPPStreamCompiler
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 ptr CNAGG_j
  arg 1 cell @CM
  arg 2 pick 0
  arg 3 pick 0
  arg 4 pick 0
  arg 5 pick 0
