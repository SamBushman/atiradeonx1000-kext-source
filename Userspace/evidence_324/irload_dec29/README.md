# IRLoadConst__removeFromList: stock 0x10451c (32 B region, 8-word body) vs head 0x1c6e60

Static/SMT (Fork G, Dec 29). Both are 8 straight-line words ending in `bctr`; the "different tail" I
first saw is the NEXT function in each image (stock 0x10453c.., head 0x1c6e80..), not part of this body.
Stock: lwz r9,0(r3); mr r5,r4; lwz r2,0x6c4(r4); lwz r12,0xc(r9); lwz r4,0x30(r2); mtctr r12; rlwinm r4,r4,25,31,31; bctr
Head : lwz r2,0(r3); lwz r9,0x6c4(r4); mr r5,r4; lwz r12,0xc(r2); lwz r4,0x30(r9); mtctr r12; rlwinm r4,r4,25,31,31; bctr
Only difference: r2<->r9 allocation (and the scheduling of `mr r5,r4`, which has no dependency on either).

`smt_removefromlist.py` (z3, symbolic regs + array memory, executes the real words): PROVED equal tail
CTR (bctr target), r1, r3, r4, r5, r12, r13..r31, the 4 loads (same address, width, order); no stores; LR untouched.
r2 and r9 differ at the tail (swapped values); r0,r6,r7,r8,r10,r11 equal. Mutation control: 28 single-bit operand mutants of
the head body, 0 survive (decoder rejects unmodelled SPR/Rc bits; first run had 4 survivors from an under-decoded mtspr/Rc - fixed).

Callee audit (is r2/r9 observable?): the only data pointer to the fragment is the IRInst-derived vtable slot 4 (stock 0x1ea470, head 0x1db980);
its slot 3 (the bctr target, +0xc) is `IRLoadConst__removeFromListEx` (stock 0x104e20, head 0x1186b0). Both entries read only r1, r3, r5
(+ callee-saved saves via stmw r29/r30..); r2 and r9 are written before any read in both. r2/r9 are volatile (Darwin PPC32 ABI), so
no caller may rely on them after the virtual call either.

Verdict: SEMANTICALLY EQUIVALENT (register renaming; r2/r9 volatile and unobservable by the callee). Not a rebuilt defect, no deviation
to report, no kext issue. Closure: callee `IRLoadConst__removeFromListEx` is itself DIFF-LEN open (stock 0x104e20 / head 0x1186b0), so
a tail-thunk-style conditional closure applies; the fragment has no ledger row of its own (stock side is unowned code 0x10451c,
head row `IRLoadConst__removeFromList` 0x1c6e60) - H to decide if a row is needed.
