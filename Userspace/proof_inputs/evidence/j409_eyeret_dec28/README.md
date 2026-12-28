# j409: G InterpolEye return-register check (diagnostic, NO ledger change)
Runs h7_f409_eye00 (12 rows, ledger_eyeret_00 82e3fc8d) and h7_f409_eye01 (9 rows, ledger_eyeret_01 8bf3511c), G spec auto_cf_00/01, image 6a22a35c, ARENA_KB 256, FLOATARGS=1, partner next, 100 trials (200 for d rows = 2 modes). DONE, head.out md5 stable x2, local == G5.
table.tsv: per-row head DT counts and the first differing r3 (need-i) / f1 (need-d).
Controls NO0000, NO0010, NO0100, AllFlat: 0 DT, stock-normal 100/100.
need-i rows (NO0200w, NO0210w, AllFlatw): DT 100/100, rebuilt r3 junk vs stock small integers (8, 0x10, 3).
need-d rows (14): DT 78-92 of 200; stock f1 is a tiny leftover, rebuilt f1 = the first double argument unchanged.
The Eye rows stay NOT-ESTABLISHED (inclusive only) per coordinator Dec 28; no row moves.
