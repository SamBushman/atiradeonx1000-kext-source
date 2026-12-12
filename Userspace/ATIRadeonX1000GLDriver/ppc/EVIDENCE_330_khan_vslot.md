# #330 - stock 0x127fe8 un-folded from LandingPad__resume_127fd8 (Dec 12, fork F)

Fix: `part_039.c` / `ledger.tsv`: `LandingPad__resume_127fd8` 32 -> 16 bytes (the landing-pad fragment only), new function `KhanChip__vslot2_setField2cTo0x100` @ 0x127fe8 (16 bytes: `lwz r2,8(r3); li r0,0x100; stw r0,0x2c(r2); blr`, vtable slot 2 of KhanChip, DATA___const +0x1c20).

## Link-tree diff, HEAD~ (817f38bc) vs fix (Tools/userspace/datacheck.sh, link_corpus.py on both)
symbol_map.tsv identical (sorted). Files that differ: data.s (1 line), decls.h (+1 extern), part_039.c (the split), rewrites.txt (local-rename count 235394 -> 235392).
```
data.s:  .long FUN_00127fd8+16   ->   .long KhanChip__vslot2_setField2cTo0x100
```

## Audit: data words that name code (link tree data.s)
| tree | words naming a corpus function / raw entry, exact | with a +offset |
|---|---|---|
| before | 1996 | 1 (`FUN_00127fd8+16`) |
| after | 1997 | 0 |
The other 356 `.long sym+N` words name C++ typeinfo vtables (data). Stock-side scan of every __DATA word that is a 4-aligned address inside __text against the new ledger (`Tools/userspace/data_code_ptr_audit.py`, full list `evidence_330_data_code_ptr_audit.tsv`): in __DATA,__const 3 words fall strictly inside a function (+0x1a48 0x20000, +0x1a58 0x20000, +0x1b58 0x10000); they are numeric fields of the repeating record {cstring, int, int, fn pointer} (neighbours 0x2c0, 0x300, 0x2), not code pointers. 80 __const + 2 __const_coal words are in __text but owned by no ledger function: they are emitted as `_raw_entry_<addr>` (56 raw-entry words in data.s, all exact). The __data / __gcc_except_tab hits are constants and LSDA offsets.

## Image (G5, ~/rung3/gld_khan330, build.rc 0, 0 COMPILE FAIL, nm 7922 symbols vs 7921)
Fixed image `gld_khan330` md5 ce6096de0877d0a310ef6dba978e2510; unfixed control `gld_159171a8` (HEAD before the fix) md5 d75f4e4add4e76c7b3504733ea633fd9. __text 0x1c80d8 vs 0x1c80f8. A flat disassembly diff is dominated by the 0x20 shift of every later address (253 functions differ after branch targets are symbolised; the rest are data/text address immediates), so the proof of "only that function split" is the link-tree diff above (same source, same flags).

## fnfuzz imp row gld_initContextHardwareState (fnfuzz_F6, E4 flags, interposed, 300 trials, ledger regenerated from each image's nm)
- unfixed image gld_159171a8: `RESULT: FAIL`, 1 differ, trial 150 stock st=0 r3=50009aa8 / rebuilt st=10 (the #330 fault).
- fixed image gld_khan330: `RESULT: PASS`, 0 differ, 1 uninformative.
