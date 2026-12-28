# TParseContext v4 (fork G, Dec 27) from H's j256 fault table (tpc_v3b_dec27/fault_table.tsv), decoded in v3b_decoded.tsv (stock libGLProgrammability symbols).
Fault classes -> model:
- std::_Rb_tree lower_bound/find on this+0x30/+0x34 and on symbol-table levels (extensionErrorCheck, initializeExtensionBehavior, insertBuiltInArrayAtGlobalLevel, findFunction): header node (this+0x34 / level+4) was a random pointer; now GP_HDR (parent = GP_NODE 50% else empty, left/right self), GP_NODE key = COW string rep.
- COW string args (`text`, `identifier`; parseVectorFields/parseMatrixFields/reservedErrorCheck/nonInitErrorCheck/executeInitializer/unaryOpError): GP_STRREF {+4 = rep+0xc}.
- vtable results dereferenced (lValueErrorCheck +0x30(r3), canNodeBeRemoved/isConstructor, constructStruct 0(r3), addConstStruct/addConstMatrixNode): vtable slots are now fnqp (pointer-returning host callbacks, 70%) instead of 0/1 ints.
- arrayErrorCheck: ptUserDef -> GP_VEC (zero vector) for TType::setStructSize.
- publicType -> GP_PT (4 object pointers).
Not run natively; the emulator cannot execute glprog. Native results decide.
