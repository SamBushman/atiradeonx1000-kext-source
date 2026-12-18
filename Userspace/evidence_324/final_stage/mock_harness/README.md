# Mock + fault harness, offline stage (Dec 18, fork G)

Tools: Tools/userspace/mock_inventory.py (static import inventory of the stock GLDriver rows NO-EVIDENCE / NOT-ESTABLISHED, from proof_ledger PROOF_LEDGER.tsv + extent_check.tsv),
Tools/userspace/nohead_classify.py (every NO-HEAD row of proof_inputs/static/*.tsv against the head image symbol tables + stock call sites). Stock image md5 5d63b5e3 (GLDriver), head md5 per HEAD_SET.md.

## Inventory (inventory.tsv, import_classes.tsv, summary.txt)
3,480 rows (2,054 NO-EVIDENCE + 1,426 NOT-ESTABLISHED). Reachable import classes (static `bl` closure through internal callees; stubs resolved from the indirect symbol table, 87 stubs):
no import at all 1,555 (1,077 + 478) - plain/ctx candidates, no mock needed; libc str/mem 1,531; other (mostly _Unwind_Resume landing pads, keymgr, glg*/glp* library calls) 1,504; alloc 211; iokit 122; libm 74;
os 103; cf-objc 89; gl-lib 61; lock 21. Rows with an indirect call (bctrl/bctr through a function pointer or vtable) 1,948, of which 463 have no import: **the hardware-facing command emission goes through
function-pointer tables that a static import closure cannot see**; those rows need the pointed-to function supplied (a mock object graph), not only import stubs. Not resolved statically, listed as such.
Top direct imports: _Unwind_Resume 306, memset 261, memcpy 100, malloc 44, io_connect_method_scalarI_structureI 30, realloc 28, free 25, io_connect_method_structureI_structureO 12, pthread_mutex_lock/unlock 11/8,
io_connect_method_scalarI_scalarO 7, IOServiceOpen 3, IOServiceClose 4, IOConnectMapMemory 2.
concurrency.tsv: the 21 rows reaching pthread_mutex_* / keymgr locks: NOT covered by this harness (single thread), listed for a later multi-threaded test.

## NO-HEAD (nohead_classified.tsv): 783 static-tier rows, not 482 (the count the coordinator quoted is not reproduced; this is all rows with static_class NO-HEAD in proof_inputs/static/*)
- libGLProgrammability 602: **547 are present in the head under their C++ mangled name** (the static tier compared names without demangling); 55 have no symbol (std:: template instantiations, operator new, save_world/eh_rest_world, _dyld_func_lookup_call_*).
- GA 40, VA 38, GLDriver 40: Apple crt/atexit machinery (check_cxa_atexit, find_atexit_10_3, get_globals, add_routine, run_routines, atexit_common), keymgr/pic_jump stubs: the head links its own crt; not a transcription finding. Not run.
- GLEngine 3 (saveFP_from_f19/24/27 millicode), libGL 1 (dyld island): linker-generated.
- **GLDriver 59 real functions with no head symbol under any name** (Loop*/Lane*/Liveness*/lanesToRgbMask/List__freeAllNodes/LaneMatchTable__eqKeys...; shader-compiler backend). In the stock none has a direct `bl` caller; 20 of the 59 have a data-word pointer in stock (vtable entries: dtors, deleting dtors, clone, getKindName, verify), 39 have neither a direct caller nor a data pointer.
  Not established: whether the head inlined them, names them differently, or lost them. Per the user directive none is called dead; each gets run in isolation from the stock image (the head side needs the address found by byte/behaviour search or is recorded MISSING).

## The 59 GLDriver functions without a head symbol (Tools/userspace/missing_fn_pair.py, missing_fn_search.py)
Dec 18 offline result, NOT yet run in isolation (G5 busy): the head holds them as ANONYMOUS code. The head corpus names a function only for the rows it transcribed; the head symbol of the mapped neighbour
(e.g. Block__isSimple 0xf9720) is followed in the image by the code of the unnamed ones (0xf9760 = stock LoopHeader::getKindName 0xe77c0: same logic, absolute lis/addi instead of the stock's PIC mflr/addis).
Instruction-level matching therefore finds nothing (missing_gld_instr_similarity_negative.tsv: 58 of 59 'MISSING' by similarity, a method artefact: stock PIC vs head absolute code), pairing by neighbour interval does.
- 50 stock functions: head piece found by position (COUNT-MATCH: as many head code pieces after the mapped neighbour as stock functions; sizes track: stock 80 -> head 68, 132 -> 120 ...).
  Independent confirmation by the head VTABLE for 5 of the 20 vtable-referenced ones: stock slot -> head slot value == the paired piece (LoopHeader::clone fe980, LaneMatchTable::eqKeys 18c034, LoopFooter::getKindName 1be480, LoopHeader dtor 1be610 / deleting dtor 1be620).
- 15 vtable-referenced: head vtable not located by anchors (the stock vtable's neighbours are not mapped rows): the pairing stands on position/size only.
- 9 functions (Loop__unrollExceedsLimits, LoopInfo setCounterPhi/matchCounterInit/matchCounterStep/matchExit, Liveness applyInstEffect/allocLiveTable/markUsedBits, List__freeAllNodes): COUNT-MISMATCH, not located. Not MISSING: undetermined.
- Result per function so far: FOUND-anonymous(candidate) 50, UNDETERMINED 9, MISSING 0. Next step = run each stock function and its head piece on the same inputs (fnfuzz row with the head address) with stock-copy and rotated controls.

## Interposer extension (fnfuzz.c, branch fnfuzz-solo-mode; compiled clean on the G5 Dec 18, not yet run)
- stub class now includes `io_` (the MIG IOKit calls io_connect_method_* were REAL calls before, because the prefix list had only `IO`); 6 argument registers hashed for them.
- FNFUZZ_FAULT="name:N:val,..." (Nth call, N=0 every call; allocators: real libc except the faulted call, which returns NULL), FNFUZZ_FORCE="name:val" (constant reply),
  FNFUZZ_BUFARG="name:ptrarg:lenarg|*K" (contents of the buffer handed over are folded into the trace; image/stack words normalised), FNFUZZ_OUTBUF (seeded reply bytes), FNFUZZ_REPLYSEED=k (reply set k).
- Design of the MOCK-TABLE layer for the 1,948 rows with indirect calls (to build next, in this order): (1) a function-pointer/vtable slot read by the function under test is found from the stock disassembly
  (`lwz rX,off(rY); mtctr rX; bctrl`): the object graph spec (existing `gcall`/graph spec machinery) fills the table at rY with N recording stubs (the same stub generator as the imports, slot index in the trace),
  returning seeded replies; (2) both images get the same object layout (spec offsets are the stock's; the head's field layout is checked by the existing graph-spec offset tests, #181/#330 evidence);
  (3) slot stubs log slot index + args + buffer contents like the import stubs. Rows whose indirect target is a hardware-state-dependent function (not a table slot) are listed UNREACHABLE-BY-MOCK with the reason.
