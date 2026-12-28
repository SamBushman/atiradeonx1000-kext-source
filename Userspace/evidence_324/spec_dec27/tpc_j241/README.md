# TParseContext first stock faults (H j241, FNFUZZ_REPAIR=1, 3 trials x 20 rows, breadcrumb `W fault`)
first_faults.tsv: per row, stock faulting pc, signal (10 SIGBUS / 11 SIGSEGV), count of trials, enclosing function, faulting instruction, 3 preceding instructions. bc_j241.log = raw listener log.
Classes:
1. Virtual call on an argument object whose vtable word is garbage: `lwz r12,OFF(r2)` with r2 = the arg's vtable pointer (fault address 0x4f00xxxx = arena random word): lValueErrorCheck (arg TIntermTyped*, vtable+0x28), integerErrorCheck (+0x40), containsSampler (+0x20), findFunction (+8), canNodeBeRemoved (+0x1c), constructStruct (+0x14), addConstMatrixNode (+0x18), addConstStruct (+0x38). Fix = arg object type with a vtable pointing to a table with callable slots at those offsets (fnq).
2. Global pool allocator not initialised: `lwz r3,0(r2)` inside GetGlobalPoolAllocator (97b9ff6c): insertBuiltInArrayAtGlobalLevel, extensionErrorCheck, initializeExtensionBehavior. Fix = initialise the pool allocator static (gcall of the stock initialiser) before the call.
3. Null info sink: TInfoSinkBase::append `lwz r0,4(r3)` with r3 null (97b8c84c): parseMatrixFields (sometimes), unaryOpError (sometimes), paramErrorCheck, constructBuiltIn. Fix = this->infoSink object with valid buffer.
4. reservedErrorCheck `lwz r9,0(r2)` (97b9b07c) shared by reservedErrorCheck, nonInitErrorCheck, executeInitializer: null string/symbol-table pointer.
5. parseVectorFields / parseMatrixFields / unaryOpError: std::string (pool-allocated `Sbstring`) rep pointer at -0xc(r2): string argument must be a valid libstdc++ COW string (data ptr after a 12-byte rep header).
6. arrayErrorCheck: TType::setStructSize reads 4(r4) (r4 null).
