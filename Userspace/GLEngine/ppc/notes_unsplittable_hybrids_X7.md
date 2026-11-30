# Round 7 agent X: unsplittable hybrids and joined names

Split refusals: for variables that mix alias webs (existing use-row names) with plain webs, giving the webs different names
changed register allocation in the link tree (gate DIFF). Refused splits (clientState, polygonVertexCount, iVar10 in earlier
functions, and the iVar11/iVar14 families in _gleOptimizeDisplayList) were resolved with ONE joined name per Ghidra variable.

Joined names (each role verified in the code):
- _gleTextureImagePut_Slow iVar17: forwardedArgOrCountThenImageSizeThenStrideThenColumnsLeft2
- _gleEmitTransformInstructions iVar14: operandRegisterThenRemaining2
- _gleOptimizeDisplayList iVar11: hashChainEntryThenCopyIndexThenCommandKindThenRecordBytesThenAttribOffsetThenRemaining
- _gleOptimizeDisplayList iVar14: attribDestinationThenAttribTableOffsetThenRecordHeaderBytesThenListRecordThenTexCoordCommandTypeThenCopyIndexNextThenArrayDataBytes
- UpdateLightRGBASums / VPRenderTriangleFan_body: joined names for the alias+plain variables.

Proposed source fix: split these variables in the decompiled C (one declaration per role) so the compiler sees independent
live ranges, then re-check register allocation; the mixed names then become plain role names.

FUN_ functions: FUN_000087b0/87c4/87d0 renamed fprSaveLadderFrom_f19/f24/f27 (stfd ladder entries). A `saveFP_*` prefix
cannot be used: link_corpus.py TOOLCHAIN_RE drops every save/restFP* name from the image. Gate is name-mapped (Mach-O adds
the leading underscore): tools agent_X7_tools/gate_mapped.sh, gate X7_14 IDENTICAL.
