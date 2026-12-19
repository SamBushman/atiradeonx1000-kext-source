# glprog: TAllocation__guardBlockSize / guardBlockSize read as float (fork G, Dec 18)

Branch `glprog-guardblocksize-int` (from origin/main b8d081dc), fix commit see `git log`.

* Stock `TPoolAllocator::allocate` loads the word with `lwz` (0xaa1c(r27)) and uses it twice as an integer; the d230ada0 rebuilt image loaded it with `lfs f12` + `fctiwz` (value 0, no behavioural difference). `TAllocation::checkAllocList` the same with `guardBlockSize` (`lfs f31` + `stfs`, stock `lwz r27,0xa8cc(r9)`).
* Cause: corpus `extra_decls.h` declares both `extern int`; `link_corpus.py` retypes a data symbol from Ghidra's data type, which is `float` (the word is also the 0.0 constant in the float code of part_013/014/015), so the linked tree has `extern float ... asm(...)` and the integer readers get a float load + conversion.
* Fix: `part_005.c` reads `*(int *)&SYM` into an `int` local in both functions.
* Result: fix image `~/rung3/us_f7e7d5e8/glprog/libGLProgrammability.dylib`, base `~/rung3/us_b8d081dc/...` (origin/main). image_stream_diff.py: SAME 1921, FRAME 2 (`allocate` 104->92 insns, `checkAllocList` 40->32: no lfs/fctiwz left, lwz of the symbol as in stock), STREAM 7 (`ParseAggregate`, `addConversion`, `arrayErrorCheck`, `samplerErrorCheck`, `executeInitializer`, `_eval`, `dyld_stub_binding_helper`: 1-9 instructions each, the differing instruction is a data displacement / label that moved because the text shrank by 0x50 bytes).
* Other symbols with the pattern: none. Every `extern float` line of the linked glprog extra_decls.h/decls.h other than these two is a function name (`_floor`, `_pow`, ...) or a `FLOAT_97c3....` constant, which the corpus declares float already.
* Not done: allocate/checkAllocList differential on the new image (the value is 0 in both forms); the other corpora were not scanned for the same retyping.
* Issue: #355.
