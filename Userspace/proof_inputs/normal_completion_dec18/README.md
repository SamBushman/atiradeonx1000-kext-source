# Normal-completion specs for the fault-only rows (fork F, Dec 18; H request after the VERIFIED-DIFFERENTIAL demotion cce9711f)
Goal: valid object graphs so stock completes (st=0). Emulator verdicts only (SELF-HIT = the emulator reaches the block under harness semantics); H decides on the real run.
Uses `type NAME SIZE share` (one instance per function) so the iterator argument is an interior pointer into the SAME rep the string's data pointer uses (`ptr OFF TYPE 100 +DELTA` / `arg N ptr TYPE 100 +DELTA`).
## Done
- `std::string::erase(iterator)` rows 97c15238, 97c15250 and `erase(iterator, iterator)` rows 97c152bc, 97c152d4: nc_erase1.spec / nc_erase2.spec, 4 commands in normal_completion_cmds.tsv, all SELF-HIT in the emulator. Model: COW string (len 0x10, cap 0x20, refcount 0) with data = rep+0xc, iterators = rep+0x10 (+0x14). Why the old rows faulted: random args made `pos = iterator - begin()` wild, so replace() threw out_of_range or faulted.
