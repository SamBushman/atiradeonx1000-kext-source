# argreg audit (fork G, Dec 19): stock vs rebuilt argument-register live-in

Tool: `Tools/userspace/argreg_livein_diff.py STOCK.dis STOCK_LEDGER.tsv REBUILT.dis REBUILT.nm [extra ledger]` (needs `otool -arch ppc -tv` dumps incl. `__textcoal_nt`, `nm -n`).
`ARGREG_ALL=1` prints one `ALL` row per compared function with stock/rebuilt direct and with-calls live-in sets (r3..r10, f1..f13).
Rows: STOCKONLY (stock reads the entry value; rebuilt neither reads nor passes it on; a dropped parameter) / REBUILTONLY (rebuilt reads an argument register the stock does not: -O0 spills of K&R parameters, mostly benign, triage list).
`diff_{gld,gleng,glprog,ga,va,libgl}.tsv` = head3xx4 vs stock (first version of the tool, superseded by the jump-table decode below; re-run files `*_v2.tsv` follow).
`gleng_b82aadc8_232_verdicts.tsv` = per-function verdict for all 232 prototypes b82aadc8 changed: 231 OK-dead, 1 FAIL-direct-read (`_glTexEnvf_Exec` f1, issue #381). `verdict232.py` produced it; `pathshow.py FUNC DIS LO HI REG` prints the shortest unwritten path to the first read (used to decode the false positives).
