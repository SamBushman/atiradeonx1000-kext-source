# D38 callee audit: _glGetQueryiv_Exec (H's j172 chunk 01 D38-OK candidate; fork G, Dec 27)
Row: realDT 0, r3-only DT 89/100, stock-normal 90, same-copy 0, rot ok, blocks 15/15 (x172_01p/d38.tsv).
- Declared return in the GLEngine corpus: `void`. Source call sites: none (0) — not called from C.
- Stock disassembly callers (exec_consumers_audit_dec20b.txt): none; the entry is reachable only through the dispatch table slot, whose consumers are the void GL API (audited unread in d38_j137_void_entries.md).
- Body: head r3 = ctx+0x7574 (void-leftover class, same as the D38 chunk-00 rows); stock leaves a varying r3.
Conclusion: void-leftover, no reader → inclusive line (DEVIATION-TESTED) as _glBindBuffer_Exec/_glBindTexture_Exec. Closes only with per-row return-path coverage (15/15 blocks hit) + ledger return type v, both satisfied per H's table.
Also checked: the other chunk-01/02 r3-only rows have incomplete true-extent blocks (D38 needs full coverage), so no audit is needed unless F lifts coverage; chunk-01 GenBuffers/GenFences/GenQueries (13/13..14/14 blocks, r3-only DT 56-67, rotboth 0) fail on rotboth, not D38.
