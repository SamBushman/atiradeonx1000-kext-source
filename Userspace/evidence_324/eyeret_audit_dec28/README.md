# Eye/Clip interpolator slot consumer audit (G, Dec 28 ~11:45 G5) — static, per-word, stock + head
Tool: consumer_audit.py IMAGE 49c4,49c8,49cc. Per-word capstone decode (own read/write sets: capstone has no regs_access for PPC), finds every `lwz rX,0x49c4/0x49c8/0x49cc(rB)`, follows rX to its `mtctr`+`bctrl`/`bctr`, then walks the CFG from the return point to the FIRST r3 / f1 event per path: READ, WRITE, RET (blr, value forwarded to the caller), TAIL (bctr/out-of-function), CALL (callee may take it as an argument: unproven). Transitive pass: enclosing function (static/GLEngine.tsv ranges) of every forwarding site, all direct `bl` callers, walk again, depth<=3, address-taken words reported.
Files: audit_stock.txt (sites), audit_stock_transitive.txt (stock, full), audit_head.txt (head 6a22a35c, written when finished).
Stock results (11 sites; head has the same 11):
- slot 0x49cc (Clip) 51508/51544/d7bf8/d7c38: r3 READ (`or r3,r23,r3`) -> Clip r3 IS consumed; Clip rows stay typed i.
- slot 0x49c8 (Eye) d7dc4 (in _gleClipLinesPlane): r3 WRITE on every path (li r3,0 at d7dec etc.); f1 forwarded through the function's return (RET) and is not proven consumed: its callers (_gle{Feedback,Render}{Lines,LineStrip,LineLoop}Func_body, _gleSelectLinesFunc) READ _gleClipLinesPlane's own r3 but their first f1 events are CALL/RET/TAIL (callee-argument or forwarded again) -> UNPROVEN.
- slot 0x49c8 (Eye) ebb0c/ebb44 (in _gleClipPolyPlane): r3 AND f1 forwarded through RET at the epilogue 0x8b80 on some paths -> _gleClipPolyPlane returns the interpolator's leftover r3/f1 on those paths; its 30 callers are *_Func_body routines (0 direct callers, 0 address-taken words: reached through function-pointer tables the scan does not resolve) whose own first r3 events are WRITE or RET again -> UNPROVEN.
- slot 0x49c4 sites: r3 WRITE; f1 forwarded/CALL (same class as above).
- Runtime-generated code: ctx+0x49c8/0x49cc can also be set to ctx+0x49d0/0x49d8 + 0x20 (generated code, part_000.c:2087/2088) — not statically auditable.
VERDICT: no Eye row is proven RETURN-UNCOMPARED-NO-CONSUMER. All stay NOT-ESTABLISHED (no row moves) until the transitive callers (function-pointer tables of the *_Func_body routines) and the f1 CALL events are resolved AND a native DT is shown.
f1 loop-invariance note: the Clip/0x49c4 call loops (e.g. stock 0x514e8..0x51580) pass f1 into successive interpolator calls without rewriting it; if any interpolator reads f1 as its edgeT argument this is a real dependency on the callee leaving f1 untouched. Open check: run the Clip rows typed d (f1 compare) in the emulator, and the entry-side f1 events of each Clip callee.

## ret_need heuristic issue (to record, coordinator Dec 28)
ret_need.tsv (ret_type_audit_dec19) marks a row D when r3 (or f1) is written inside a bounded 12-instruction window before a blr, with no CFG and no consumer analysis (its own README: "a void function that happens to write r3 before returning counts as D"). Void functions that use r3/f1 as scratch (InterpolEye NO0200w: stock `lwz r3,0x5150(r3)` is a bit-test scratch; NO1000: stock `lfs f1,0x38(r4)`) therefore get need i/d, which forces the typed-i/d ledgers whose credits then fail on harmless scratch differences, or (when typed i/d and the run passes) would assert a return value the program never uses. Rule: a typed-i/d credit on a row whose r3/f1 write is scratch-only (no READ at any caller, per this audit) must not be read as proof of a return value; such rows need the consumer audit (RUC class, inclusive only) instead of the need=i/d typing.
Emulator check (Dec 28 11:50): Clip rows NO0000/NO0200/NO1000 typed d, 60 trials: 0 stock-vs-rebuilt f1 differences (coverage gap only) -> Clip interpolators leave f1 identically in both images; the loop-carried f1 dependency is consistent between stock and head (emulator evidence only).

## Closure result (Dec 28, closure.py, per-word CFG walk, stock + head)
Roots: every `bctrl` through ctx+0x49c4/0x49c8/0x49cc; callers, tail-branches and ctx+0x4a08 slot installs/loads followed upward to GL API terminals.
| slot | reg | stock | head |
|---|---|---|---|
| 49c8 Eye | r3 | 0 consumers, 0 unproven, 11 void-API terminals | 0 / 0 / 13 |
| 49c4 array | r3 | 0 / 0 / 0 | 0 / 0 / 0 |
| 49cc Clip | r3 | 4 READ consumers (`or r3,..,r3` in _gleClipPoly/_gleClipLines) | 4 READ consumers |
| 49c8 Eye | f1 | NOT CLOSED (1961 reads reached via callee-argument model, ~25k unresolved indirect calls) | NOT CLOSED |
Terminal rule assumption: `_gl*_Exec/_Comp/_CompExec` API entries are void (except Gen/Is/Create/Get*...), listed in closure_*_r3.txt as TERMINAL-API-VOID.
Verdict: Eye need-i rows (r3): no reachable consumer -> RETURN-UNCOMPARED-NO-CONSUMER, inclusive only, never strict.
Eye need-d rows (f1) and anything unproven: DEVIATION-TESTED (D38-class, native DT j409, consumer not excluded), separately disclosed, never strict. Clip r3 is consumed and matches (rows typed i correct).
JIT generator bounded (_gleBuildInterpolateFunc + fixed *AVRTC chunks) and only affects the callee at the slots, not the static rows' consumers. No issue filed (no consumer found).

## Exec-level audit of the 20 j410 r3-DT rows (Dec 28, `TBLFILTER=1 closure.py IMG side fn:<rows+Exec/Comp twins> r3`)
Roots: the 17 distinct API families (Exec, CompExec, Comp) of AlphaFunc, Fogf, LightModelf, Map1d, Map1f, MapVertexAttrib1dARB, Materialf, Normal3d, PixelTransferf, PointSize, RasterPos2f/3f, Uniform1f/2f/3fARB, TexGend, TexGenf, RotateXYZ.
Dispatch-table loads counted only when the base register comes from ctx+0x4680/0x4684/0x4688 and the loaded word is not the install-merge null test (`addic r,r,-1`). Result (files closure_{stock,head}_j410rows_r3_tbl.txt): CONSUMERS 0 on stock and head; terminals are void GL API entries (glRotated/glRotatef); remaining entries are the CompExec rows having no static caller inside GLEngine (called from outside the image through the compile dispatch) and one non-call load (head 0x22764, list pointer).
Without the base filter the stock showed 2 may-consumers (_gleOptimizeDisplayList via _EstablishVertexFormat): shown to be offset-collision false positives (tiny slot offsets 4/0xc matched unrelated structs).
Classification: native DT shown (j410, D38-class r3 leftover), no in-image consumer in stock or head, external callers are void GL API clients -> DEVIATION-TESTED documented deviation, separately disclosed, never strict. No issue filed (no consumer).

## NO1110w return typing (Dec 28)
_gleInterpolClipNO1110w: stock `mr r3,r7` at 0xbe730 (r7 = accumulated clip outcode, same as siblings NO1110 0xbe48c, NO1100w 0xbd934) is the only r3 write and r3 at blr (0xbe7e4) is that outcode; head computes the outcode in r3 with li/mfcr as the siblings. Real return: ret_need '-' is wrong (12-instruction backward window misses a write ~28 words before blr) and my ledger typing v was inherited. Run h7_f417_cfc02: stock r3 takes 6 values (0:87 of 200), equal to rebuilt 200/200. Fix: ledger_cfc_02_1110w_i.tsv (typed i), same spec 9cc1116f.
Other typed-v call-free rows that write r3 as a non-call value (candidates for typing review): _glePPUnlogParameters (li r3,0), _gleSubmitVertexCopy (mr r3,r10); Eye NO0200/NO0210/AllFlat are the known scratch leftovers (lwz r3,0x5150(r3)).
