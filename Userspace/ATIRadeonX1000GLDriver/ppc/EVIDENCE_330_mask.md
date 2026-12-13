# #330 criterion 2 / #332: evidenced mask for `gld_initContextHardwareState` trial 150 (image `gld_dso334`, fnfuzz F17, G5, 2026-12-13 01:0x)
Row: imp ledger row 68 (`led_dso334.tsv`), 300 trials, default layout, env in `env.sh` (STACKFILL=0, STACKFILL2=5a5a5a5a, RUNINIT, NANCANON, FLOATARGS, LISTUNINF, LAZYSTOCK2, INTERPOSE + nargs_gld.tsv, ALARM_US=600000000). `c2c8` = the stock's child-pid word (already evidenced under #330). Scripts: `runall.sh`; allocation logs: `mhook.c` (default-zone malloc/calloc/realloc/free logger, `DYLD_INSERT_LIBRARIES`) with `FNFUZZ_ONE=S:150 / R:150`; `alloc_delta.py`.

## 1. The differing words are heap pointers; the difference is the allocation history
Arena of trial 150 (`FNFUZZ_VERBOSE` + `DUMPTRIAL=150`, c2c8 masked), word-by-word diff, `arena_diff_trial150.txt`:
| arena word | stock | rebuilt | stock - rebuilt |
|---|---|---|---|
| 0abc0 | 02301390 | 02301420 | -0x90 |
| 0abd0 | 02302800 | 023017d0 | +0x1030 |
| 0ac5c | 02302cd0 | 02301ca0 | +0x1030 |
| 0acc4 | 02302810 | 023017e0 | +0x1030 |
All four values lie in the malloc tiny region (every tiny-size allocation of the trial's malloc log is in 0x0230xxxx; see below). The VERBOSE layout (used for the dump and the log) differs from the default layout (heap at 0x01b0xxxx, F's earlier 6-word list), so the word VALUES differ between layouts; the OFFSETS were validated in the default layout by the paired runs of section 2.

Allocation history (`alloc_delta_out.txt`, logs `mlog_S.txt` 792 events / `mlog_R.txt` 537 events, trial 150, FNFUZZ_ONE):
* The stock has exactly 255 events the rebuilt does not: `malloc(0x3c)` x1 and `calloc(0x14)` x1 (the keymgr key-14 state: `get_globals`), and `malloc(0xc)` x253 (`atexit_common` entry copies) - the stock's private atexit registry of `Compiler__initStaticLocals` (EVIDENCE_332_atexit.md).
* After removing those 255 events the two (operation, size) sequences are IDENTICAL over all 537 events.
* Returned addresses of the 537 matched allocations: before the extra events 250 of 250 equal; after them 65 equal (other size classes), **31 shifted by exactly +0x1030**, 2 swapped (see below).
* **0x1030 = 253 x 16 (malloc(0xc) rounds to a 16-byte tiny chunk) + 0x40 (malloc(0x3c)) + 0x20 (calloc(0x14)) = 0xfd0 + 0x60**: the three +0x1030 words are exactly the blocks allocated after the stock-only events.
* The -0x90 word: a `calloc(0x18)` and a `calloc(0x14)` right after the extras (#483 / #485 of the aligned sequence) receive the same two freed tiny chunks in opposite order (stock 0x2301450 / 0x23013c0, rebuilt 0x23013c0 / 0x2301450: +0x90 / -0x90); the free-list order is a function of the earlier addresses, i.e. of the same allocation history.
Nothing else differs in the allocation sequence: same sizes, same order, same frees.

## 2. Paired runs with the mask (default layout, 300 trials; mask M = c2c8,abc0,abd0,ac5c,acc4)
| run | image / ledger | mask | result |
|---|---|---|---|
| unmasked pair | dso334 | c2c8 only | **1 differ** (trial 150: st=0 r3=50009aa8 both, digests differ) |
| masked | dso334 | M | **0 differ, PASS** (`B_dso334_masked.txt`) |
| stock-copy control | stock copy of the stock | M | 0 differ, PASS |
| mismatch control | dso334 with the ledger pointing at gld_initContextDispatch | M | **FAIL: 31 of 300 trials differ** (first trial 8: stock st=10, rebuilt st=0) |
| each word necessary | dso334, M minus abc0 / abd0 / ac5c / acc4 | | **1 differ in each of the four runs** (so none of the four masked words is redundant) |
| mask does not hide #330 | UNFIXED image (gld_159171a8, KhanChip vtable bug) | c2c8 only | 1 differ: trial 150 stock st=0 r3=50009aa8, **rebuilt st=10 r3=0** |
| | UNFIXED image | M | **same: 1 differ, rebuilt st=10** (the status/r3 difference is not covered by any mask) |
The mask hides 4 words of the arena only; status, r3 and every other arena word are still compared.

## 3. What is established / not
Established: on the fixed image the row differs only in 4 heap-pointer words of trial 150; the stock has 255 extra allocations (253 x malloc(0xc), malloc(0x3c), calloc(0x14)) in `Compiler__initStaticLocals` that the rebuilt does not (deliberate, #332 / #69), after which the sequences are identical; the pointer deltas equal the tiny-chunk bytes of those extras (+0x1030) or a free-list swap (+-0x90). Not established: the per-word pointer values in the default layout (only the offsets were validated there, by the paired runs).
