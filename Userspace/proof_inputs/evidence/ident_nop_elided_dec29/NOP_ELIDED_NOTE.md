# IDENT-NOP-ELIDED proof note (Fork G, Dec 29; coordinator ruling ~08:00)

Extension of the trailing-nop IDENT rule: for the 9 rows in `IDENT_NOP_ELIDED_rows.tsv`
(3 pure bodies + 6 NOP-ONLY) the stock and head bodies are word-for-word equal after removing
every `0x60000000` nop and re-indexing internal branch targets (`nopelide9.py`, output
`nopelide9_out.tsv`; all words decode as PPC in both images). Proposed state: PROVEN-STATIC,
scoreboard sub-class **IDENT-NOP-ELIDED** (separable/countable).

Conditions verified per row (nopelide9.py):
* (a) no PC-relative address arithmetic: no `bcl 20,31,+4`/bcl-to-next, no lis/addi(ori) pair forming an
  address inside the body, no jump table. Only indirect branches: `gldEmitPacket_reg880` has 2 bctr/bctrl,
  both through registers loaded from ctx+0x275c style external pointers (not internal addresses), identical
  stripped words stock vs head.
* (b) internal branches re-indexed: stripped-index (src,tgt) lists identical stock vs head
  (recordFlagsPending20: 2, recordFlagsPending2: 2, isAncestorOf: 3, others 0). No internal branch targets a nop.
* (c) no reference into the body interior from outside: scan of every b/bl/bc in the text of each image and
  every aligned data word of every segment (vtables, pointers): 0 hits into (start, end) in both images.
* (d) no length/alignment reliance: all 9 bodies end in blr/b/bctr; after the body there is either nothing
  (head, next symbol adjacent) or nop/zero pad (stock `gldEmitPacket_reg880`, recordFlagsPending*). Caveat for
  `IRInst__replaceExtraData`: the stock bytes 0x10451c..0x10453c (8 words) are a separate code fragment
  (lwz/…/bctr, not part of this body, not inline data), outside the ledger size 0x3c; the head has no such
  fragment adjacent. That fragment is not reached by fall-through (preceded by blr) and is a different (unlabelled)
  entry; flagged for H, not relied on by this row's equivalence.

Mutation controls, per row individually: flipping one bit of a non-branch non-nop head word is detected 9/9;
branch retarget (+4) of an internal branch detected 3/3 where the row has one
(recordFlagsPending20/2, isAncestorOf), n/a for the other 6 (no internal branch).

The 5 tail thunks (`_gldFlush`, `gld_submitRingIfNeeded`, `gldDeleteFragmentShaderObject`,
`glDeleteVertexShaderEXT_impl`, `scDisassembleILImpl`) stay OPEN (closure conditional on callees;
counted, flagged), not part of this list.

## Addendum (Dec 29 07:57 PST): IRInst__replaceExtraData stock fragment 0x10451c..0x10453c closed
(a) Body = stock 0x1044e0..0x10451c (0x3c, equals ledger size); last word 0x104518 is `blr` (unconditional), so no fall-through into the fragment.
(b) The fragment IS targeted: stock data word __DATA,__const +0x1320 (VA 0x1ea470) = 0x0010451c, in a table between function pointers 0x104e20 and 0x1cd7b0 (vtable slot 4 of IRInst). No code branch/call targets it. The project's own artefacts already treat it as a separate function: `unowned_code/ledger.tsv`/`reachability.tsv` row `0x10451c 32 IRLoadConst__removeFromList` ("wired: pointed to by a data word, pointer identity verified by data_compare"), `names_F1x_C1_func.tsv` (`orph_10451c` -> IRLoadConst__removeFromList, vtable slot 4), `evidence_330_data_code_ptr_audit.tsv` (UNOWNED). `code_owners.tsv`/`code_extents.tsv` list it under IRInst__replaceExtraData only as the adjacent owner of the unowned bytes.
(c) True extent per the leader/ledger rule: replaceExtraData = 0x3c (as in PROOF_LEDGER); the fragment is its own 32-byte function entry, not part of its extent. Head has the counterpart `IRLoadConst__removeFromList` at 0x1c6e60 (data-pointer 0x1db980), not adjacent; it is NOT word-identical to the stock fragment (r2/r9 swapped, different tail) - a separate row for its own proof, unaffected by this one. Head has no trailing fragment after 0x117d10; its tail is nops only (0x117d54..0x117d60).
Conclusion: replaceExtraData's extent is unchanged by the fragment; the caveat is closed for (a)(b)(c). Separate finding: IRLoadConst__removeFromList (stock 0x10451c / head 0x1c6e60) is an unledgered-row-with-different-allocation case to be proven on its own.
