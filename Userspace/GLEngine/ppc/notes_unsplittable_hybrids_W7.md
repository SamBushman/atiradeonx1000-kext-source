# Round 7 naming, agent W: placeholders left in place and why

Function list: `r7_W.txt` (60 functions). Row files `names_loc7_W_01..13.tsv`; every committed state was gated
IDENTICAL (last gates W7_40 / W7_42). The 8 functions below were gated variable by variable (gate loop W7_11..W7_39,
one candidate group per function per gate, a failing group dropped): the variables listed under "refused" are the
only placeholders of my list that stay.

## RESOLVED: why the gate refused the renames (root cause) and the fix

Earlier text of this file listed 8 functions whose variables the gate refused as a pure register permutation. Root cause,
found by diffing the LINKED source (`ev/gleng_link/part_NNN.c`) of the base and the candidate (`_gleSetFunctionIDFromArray`):
`Tools/userspace/link_corpus.py unrename_locals/rename_back` takes every renamed variable back to its Ghidra name, runs the
rewrites and gives the name back. A Ghidra variable that carries ONE real name on some webs and is still a placeholder on
another web is compiled as ONE variable under that name (base linked text: `glContextWord48dc = *(int *)(arrayState + 0x184)`
where the corpus text has `iVar7`). Renaming the remaining web to a SECOND name makes the variable "split into several real
names": it then stays split in the compiled source, i.e. two variables where the stock code has one, and the allocator
assigns different registers (pure r5<->r11 style swaps, identical instruction sequence). Not a naming-order or
alphabetical effect (tested: rank-preserving names, declaration moved to start/end of the block: no consistent effect).
Fix (no source-level change needed): give ALL webs of such a Ghidra variable ONE joined name (`rn.py ren` of the sibling
name plus a row for the remaining webs, or one whole-variable `local` row). Gate W7_47: 0 functions differ.
Joined names: `runBackFacingThenPolygonVertexCount` (QuadStrip iVar9, RenderFlat iVar10, TriangleFan iVar9),
`glContextWord48dcThenElementStride`, `typeFormatOkThenPixelPackBuffer`, `filterRecordThenImageEndOffset`,
`glContextThenImageSizeThenElementSize`, `texturingEnabledThenFacingChanged`,
`texEnableBitsThenLitVertexThenRunVertexCountThenCullResultThenLightFuncOffset`, `swapTargetListThenFlipCursor`,
`runVertexCountThenCullResultThenBackFacing`, `drawCountThenGlErrorCode`,
`indexSizeThenClipLineResultThenPrimitiveVertexCount`. No local register variables or declaration reordering were needed.

## FUN_ millicode functions (4): named

`FUN_000087ac`, `FUN_000087c0`, `FUN_000087cc`, `FUN_00008b68` -> `fprSaveMillicodeFromF18`, `fprSaveMillicodeFromF23`,
`fprSaveMillicodeFromF26`, `fprRestoreMillicodeFromF28` (entry points into the FPR save/restore ladders; `save`/`rest` prefixes
are avoided because the link layer drops them as toolchain names). Gates W7_43 / W7_47: 0 instruction differences, data
identical, `nm` differs by exactly these 4 names (accepted by the lead).

## Suspected corpus defects (reported, not changed)

- `_gleBuildModelviewTransformFuncNO`: `elementRegisters[15]` is indexed with 16 entries (loop of 0x10) and the
  16th is read as the separate local `local_34` (adjacent-locals frame split, class #282).
- `_gleBuildNormalTransformFuncNO_body`: `local_50[13]` is walked with 11 entries; the array declaration size does
  not match the loop (class #282 candidate).
- `_gleExecuteClippedVertexArray`: `local_e0..local_d4` (4 indices) and `local_90/8c/88/84[5]` are frame arrays
  whose addresses are passed to the clipper; they are declared as separate scalars (class #282).
