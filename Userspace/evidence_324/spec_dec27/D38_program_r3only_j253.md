# D38 evidence: Program__renumberExportInsts, Program__bindLinkRecordsToSlots (fork G, Dec 27)

Native result (H, j253, typed i, spec gen3_Program b07aed5a): head.out has 104 DT lines (100 + 4), all r3-only (stock st == rebuilt st, dg equal);
same-copy DT 0. rot.out DT lines compare different partner functions, so they are not an r3 test. Stock r3 = arg0 (0x50001000), rebuilt r3 = 0.
Both are void-leftover returns: the rebuilt source ends in a bare `return;` (part_032.c:~155 and ~207) although declared int.

Consumer audit (vexit_scan.py, no exception swallowing, r3flow control suite 36/36):
- renumberExportInsts 0x10f87c: NO-READ (r3 overwritten at its caller, part_037.c:2781 discards the result).
- bindLinkRecordsToSlots 0x10fa24: CHAINED via assignExportSlotsByKind 0x10fb54, assignOutputExportSlots 0x10fc88, assignSharedExportSlots 0x10fd98 (tail `return bindLink...`);
  all three are NO-READ (r3 overwritten at every caller).
Classification: RETURN-UNCOMPARED inclusive candidates (r3 never consumed). Block coverage: 2/31 and 2/19, so no block credit; digest/status equal in all trials.
Not credited by me; H decides ledger line. Not typed v.
