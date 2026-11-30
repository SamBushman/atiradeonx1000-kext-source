# Round 7 naming, agent W: placeholders left in place and why

Function list: `r7_W.txt` (60 functions). Row files `names_loc7_W_01..13.tsv`; every committed state was gated
IDENTICAL (last gates W7_40 / W7_42). The 8 functions below were gated variable by variable (gate loop W7_11..W7_39,
one candidate group per function per gate, a failing group dropped): the variables listed under "refused" are the
only placeholders of my list that stay.

## Refused renames (every attempt: DIFFERENT, a pure register-number permutation, identical instruction sequence)

| function | variable (webs) | names tried | gate difference |
|---|---|---|---|
| `_gleSelectQuadStripFunc_body` | `iVar9` w0: facing of the current run (-1 then backFacing) | facingOfRun, runBackFacing, polygonVertexCount-merged | `or r27/r29/r24` three-way rotation |
| `_gleSetFunctionIDFromArray` | `iVar7` w1: per-slot +4 word, clamped to 0x3ff (element stride) | elementStride, stride | `li r5 <-> li r11` (dead zero loads) |
| `_glGetConvolutionFilter_Exec` | `iVar3` (typeFormatOk / typeFormatValid), `iVar2` (filterRecord w0,w1; imageEndOffset w2) | 4 names, split and whole-variable | `r25 <-> r26` |
| `_glTexImage3D_Comp` | `iVar4` w0: glContext copy then element size | glContextThenElementSize | `r29 <-> r0` |
| `_gleRenderFlatQuadStripFunc_body` | `bVar2` w1 (facing changed), `iVar7` w0/w1/w2, `iVar10` w0/w3 | runFacingChanged, facingChanged, ... | `cmpw cr7,r0,r24` operand order |
| `_gleSelectTriangleFanFunc_body` | `piVar11` w0/w1/w2, `iVar9` w0, `iVar16` w0/w1 | role names (spareListAfterClipPlane, runBackFacing, runVertexCount, ...) | register rotation |
| `_gleDrawArraysOrElementsOutOfLine_ListExec` | `uVar11` w0: element count of the recorded call | drawCount | `r25 <-> r26` (args r5/r7 of the Core call) |
| `_gleExecuteClippedVertexArray` | `iVar9` w1/w2: clip line result / primitive vertex count | clipLineResult, primitiveVertexCount | `li r30,2 <-> li r29,0` |

Observations (all from the fdiff of the gate): the instruction text is the same except for register numbers, i.e.
the allocator breaks a tie differently when the web is renamed. It is not a dataflow change: each of these variables
was gate-accepted as an unrenamed placeholder, and many other whole-variable and per-web renames in the same
functions were accepted (see the accepted list in the row files), so the effect is specific to these allocnos
(typically the variable that is live across the run loop together with the dead `li rN,constant` stores noted in
notes K / N / O). Merging two webs under one name was accepted where a split under two names was refused
(`_gleSelectTriangleFanFunc_body piVar5`, `_gleExecuteClippedVertexArray` index values).

## Proposed source fix

Pin the allocation of the refused variables so that naming no longer perturbs it: declare each refused variable as a
GNU local register variable (`register int facingOfRun asm("r27");`) with the register the stock code uses (the
gate differences above give the stock register of each: e.g. `iVar7` of `_glGetConvolutionFilter_Exec` is the
`r26`-side value, `iVar9` of QuadStrip is the `or r27,r0,r0` one), or reorder the declarations of the refused
variables to the position their pseudo numbers had. Either is a source-only change; it needs the stock register
per variable from `cand.dis` / `base.dis` of the gates W7_6 / W7_9 (`~/g5logs/fnf_237/vn/agent_W7_9/`). Not
applied: local register variables are a code-generation change that the parity rules (`decomp-parity-user-constraints`)
make a user decision.
Placeholders that remain because of this: `_gleSelectQuadStripFunc_body iVar9*5`, `_gleSetFunctionIDFromArray iVar7*10`,
`_glGetConvolutionFilter_Exec iVar2*7 iVar3*3`, `_glTexImage3D_Comp iVar4*10`, `_gleRenderFlatQuadStripFunc_body
bVar2*4 iVar7*22 iVar10*10`, `_gleSelectTriangleFanFunc_body iVar9*5 piVar11*10 iVar16*15`,
`_gleDrawArraysOrElementsOutOfLine_ListExec uVar11*5`, `_gleExecuteClippedVertexArray iVar9*7`.

## FUN_ millicode functions (4)

`FUN_000087ac`, `FUN_000087c0`, `FUN_000087cc`, `FUN_00008b68` are not variables: they are entry points into the FPR
save/restore millicode ladders (stfd f18../f23../f26.. down to f31, and the lfd f28.. restore tail; siblings `saveFP`
@0x879c and `restFP` of the stock code). Rows `func FUN_000087ac fprSaveMillicodeFromF18`, `FUN_000087c0
fprSaveMillicodeFromF23`, `FUN_000087cc fprSaveMillicodeFromF26`, `FUN_00008b68 fprRestoreMillicodeFromF28` are
written (`~/g5logs/fnf_237/vn/agent_W7/func_rows_pending.tsv`). Gate W7_41 with them: instruction sequences 0 differ,
data identical, but `nm` differs (the gate compares the symbol names against the stock image, so any symbol rename
differs: "only in old 4, only in new 4"). A name starting with `save`/`rest` would be dropped by the link layer
(toolchain pattern), hence the `fpr` prefix. Needs a decision: accept that `nm` changes by those 4 names (then add
the rows) or keep the Ghidra names.

## Suspected corpus defects (reported, not changed)

- `_gleBuildModelviewTransformFuncNO`: `elementRegisters[15]` is indexed with 16 entries (loop of 0x10) and the
  16th is read as the separate local `local_34` (adjacent-locals frame split, class #282).
- `_gleBuildNormalTransformFuncNO_body`: `local_50[13]` is walked with 11 entries; the array declaration size does
  not match the loop (class #282 candidate).
- `_gleExecuteClippedVertexArray`: `local_e0..local_d4` (4 indices) and `local_90/8c/88/84[5]` are frame arrays
  whose addresses are passed to the clipper; they are declared as separate scalars (class #282).
