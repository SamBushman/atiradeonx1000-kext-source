## Symptoms

In the rebuilt libGLProgrammability (head354, sbs image md5 e548fc14be7bbd536c97e0477bb6674a, also `swap_head/head354` md5 73fff239...) the two C++ runtime entry points `___cxa_call_unexpected` and `___cxa_rethrow` are **undefined, lazy-bound imports from `/usr/lib/libstdc++.6.dylib`**. In the stock image both are functions inside the image (`___cxa_call_unexpected` at 0x97c19cfc, `___cxa_rethrow` at 0x97c1939c), called by the same code through in-image symbol stubs.

Observed through a forced landing (cov16 `FNFUZZ_LAND`, row `__ZNSs4_Rep10_M_destroyERKSaIcE`, chain57 rows unw39/unw45, selector -1 = the pad's `__cxa_call_unexpected` path), 20/20 trials differ:

```
AT __ZNSs4_Rep10_M_destroyERKSaIcE trial 0 mode 0: stock st=31 r3=00000000 | rebuilt st=10 r3=00000000 | args 50001000 50001100 7 150b97f0 fffffff4
same-copy control (unw40/unw46): 31 / 31;  selector +1 (unw36/unw42, _Unwind_Resume path): 6 / 6 agree
```

(status 31 = the harness guard stopping a wild branch, 10 = SIGBUS.)

## Data collected from prior investigation

- The pad code is identical in both images: stock 0x97c16650 `cmpwi r4,-1; beq; bl _Unwind_Resume; bl ___cxa_call_unexpected`; rebuilt 0x1f30 same, with `bl 0xcf158` (lazy stub for `___cxa_call_unexpected`).
- One trial with breadcrumbs (`bc_S.txt`, `bc_R.txt`, trial 0): stock, after the landing, calls `malloc(8)` (the in-image `__cxa_call_unexpected` -> `__cxa_allocate_exception`) and then branches to 0 at pc 0x97c19e58 (`W wild branch to 0`, status 31). Rebuilt: after `_LAND` there is no interposed call at all and the child dies with SIGBUS (status 10), i.e. the call went to the system libstdc++ implementation, which dereferences the harness's fake exception node.
- `nm -m` of the rebuilt image: `(undefined [lazy bound]) external ___cxa_call_unexpected (from libstdc++)` and `___cxa_rethrow (from libstdc++)`; the only `from libstdc++` imports. An in-image copy of the former exists under another name (`___cxa_call_unexpected_97c19d00` at 0x2940, a function transcribed by `names_lpD_08.tsv`) that nothing calls; no `___cxa_rethrow` function exists in the rebuilt image at all (the stock one at 0x97c1939c, which uses the image's own `__cxa_get_globals`, has no counterpart).
- Call sites in the rebuilt text: `___cxa_call_unexpected` stub called at 0x1f3c, 0x244c, 0x26cc, 0x27f0, 0x2ae8, 0x2b5c (same 6 in stock); `___cxa_rethrow` at 0x29c0 (inside the in-image `__cxa_call_unexpected` copy; 1 in stock).
- The rest of the C++ runtime in the rebuilt image is in-image (`__cxa_throw` 0xbd9d0, `__cxa_begin_catch` 0xbd540, `__cxa_end_catch` 0xbd340, `__gxx_personality_v0` 0xbd5b0, `__Unwind_Resume` 0xc1f40, `__cxa_get_globals` 0xbd420, `__cxa_allocate_exception` 0x2814). So a rebuilt-image exception is thrown and caught by the image's own runtime, but an exception-specification violation or `throw;` goes to the system libstdc++'s other copy of the runtime with a different `__cxa_get_globals`/caught-exception stack.
- EVIDENCE_325_eh_frame.md says `__cxa_rethrow (97c1939c)` and `__cxa_allocate_exception` are linked from the stock words and that a missing label made `__cxa_allocate_exception` an import bound to libstdc++. `__cxa_allocate_exception` is fixed in head354; `__cxa_rethrow` and `__cxa_call_unexpected` are not.
- Static, plus 4 short single-trial runs on the G5 (files in `Userspace/evidence_324/final_stage/mdestroy_sel_m1/`; the ONE-mode runs crash on the landing trap itself because that mode installs no handlers, so only the forked ONERUN + breadcrumb runs are used).

## Success criteria

- `nm -m` of the rebuilt libGLProgrammability shows no `(from libstdc++)` imports; `___cxa_call_unexpected` and `___cxa_rethrow` resolve to in-image functions (disassembly of the in-image `__cxa_rethrow` equal to stock 0x97c1939c modulo addresses).
- The 12 chain57 selector -1 rows (unw39/45 for `_M_destroy` and the equivalent rows for the other pads that call `__cxa_call_unexpected`) agree stock vs rebuilt over the confirm trials (same status; same interposed-call sequence), with same-copy and rot controls unchanged.

## Prior progress

- Classified as a rebuilt defect, not a harness artifact: the same input and pad entry state reach different code (in-image copy vs system libstdc++); the same-copy control agrees at 31/31 and selector +1 agrees 6/6 because `__Unwind_Resume` is in-image in both.
- Likely cause (not tested): the corpus names the in-image function `___cxa_call_unexpected_97c19d00` (so the undefined reference binds to libstdc++), and `__cxa_rethrow` is not emitted into the image (cf. #325). A fix mirrors the `__cxa_allocate_exception` label fix.
- Observability for real code is limited to exception-specification violations and `throw;`, which need an exception to be thrown inside glprog; not assessed here.
- Related: #325, #354.
