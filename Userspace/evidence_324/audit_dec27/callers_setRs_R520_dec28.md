# Caller audit: R520MachineAssembler__setRsColorFields (0x19f094) and __setRsTexCoordFields (0x19f0cc) — fork G, Dec 28 (static, stock_gld = ATIRadeonX1000GLDriver stock, ledger names)

## 1. How the rows are reached
No direct bl/b to either function exists (scan of all of __text). The only references are two vtable words: `__const 0x1eba6c` = setRsColorFields and `0x1eba70` = setRsTexCoordFields, in the R520MachineAssembler vtable (zero word at 0x1eb9a0; object vptr = base+8, so the slots are vptr+0xc4 and vptr+0xc8; decomp spells them `*this + 0xc4` and `*this + 200`). The R300 siblings are the same slots in the R300 vtable (0x1eb764/0x1eb768).

## 2. Every call site of those two slots (asm scan: `lwz r,0xc4/0xc8(rX)` followed by `bctrl` within 15 instructions; decomp grep `+ 0xc4))(` / `+ 200))(`)
slot 0xc4: R520MachineAssembler__beginNextRecord +136 (0x19fc0c); R300MachineAssembler__beginNextRecord +136 (R300 vtable); ffvpEmitEyeNormal +160, Program__packInterpolatorEntries (6 sites), R300VMachineAssembler__assembleBlock +612 — these call the vtable of OTHER classes: the packInterpolatorEntries sites call through `*(compiler+0x30c)`, which is the KhanPs hardware object (part_021.c:250 `KhanPs__ctor_129130(hwObject,...); compiler[0xc3] = hwObject`), R300V/ffvp use their own vtables (setRsColorFields appears in no vtable except R300/R520: only 2 data references in the whole image).
slot 0xc8: R520MachineAssembler__beginNextRecord +180 (0x19fc38); R300MachineAssembler__beginNextRecord +180; R300MachineAssembler__emitFetchRecord +416 (R300 only); pass_ssa_build +6032 (other class).

## 3. The only R520 caller: R520MachineAssembler__beginNextRecord (0x19fb84; part_053.c:1640-1660)
    if (this[0x1d] == 0) { recordPtr = this[0x2a] + this[0x18]*0x48; memcpy(recordPtr+0x48,recordPtr,0x48); memset(this[0x18]*0x48 + this[0x2a],0,0x48); this[0x18]=2; this[0x1d]=1;
        (*this+0xc4)(this,1,0,0,0,0);   /* setRsColorFields(this, recordIndex=1, colorIndex=0, colorSource=0, dest=0) */
        (*this+200)(this,1,0,0,0,0);    /* setRsTexCoordFields(this, 1, 0, 0, 0, 0) */ ... }
- recordIndex is the constant 1 (record byte offset 0x48); colorIndex/colorSource/texCoordIndex/present/dest are 0.
- `this+0xa8` (= this[0x2a]) is dereferenced by the same function immediately before (memcpy/memset on this[0x2a]+this[0x18]*0x48), so a NULL table faults in the caller, never in the row.
- `this+0xa8` is set by R520MachineAssembler__vslot5_beginProgram (part_053.c:1033): `*(this+0xac) = Compiler__setQueriedTableEntry4d4(compiler,0x963c,allocArg); memset(recordBuffer,0,0x963c); *(this+0xa8) = *(this+0xac)` — a zeroed 0x963c-byte (= 534 records of 0x48) table; index 1 (offset 0x48) is far inside.

## 4. Conclusion
Every call of the two R520 rows passes: this = an R520MachineAssembler after beginProgram (valid zeroed table at +0xa8), recordIndex = 1, small constant colour/texcoord fields, dest word 0. The spec domain of rs_gld_v1.spec (valid RS_TAB at +0xa8/+0x58, recordIndex in {0,1,2,3,5,14}) contains the whole reachable domain (index 1). The wild-store behaviour outside it (NULL +0xa8, huge index) is unreachable from any caller. The rows can stay strict on the spec domain; the SPEC-DOMAIN note should cite this file.
Caveat (what is not proven): vtable calls are resolved by slot offset from the vtable layout, not by running; if an unnamed class shares the R520 vtable (a subclass copying slots 0xc4/0xc8) its call sites would also need to pass the same arguments — the image has no other vtable containing these two function addresses (data-reference scan), so none exists.
