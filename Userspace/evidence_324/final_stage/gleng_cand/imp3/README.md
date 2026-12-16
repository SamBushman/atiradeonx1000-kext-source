# imp3 rows traced (fork G, Dec 15 evening)
Harness fnfuzz_gs85, head image 39c99603 (f7ee837fgh), stock 02f4a285, controls = H's stock-copy ledger/images (imp3_same.tsv, stockcopy2).
arena2/  first-differing-trial arena dumps (r27 = _glePPParse default trial 53, r100 = _glLinkProgramARB_Exec default trial 8 and graph trial 2); *_ctl.out = control: 0 differ on all three.
impdump/ FNFUZZ_IMPDUMP call lists of those trials; seq2.py: names and return values of all 33/47/49 interposed calls are identical between stock and rebuilt.
fill/    the same rows with FNFUZZ_STACKFILL = 5a5a5a5a, a5a5a5a5, 00000000 (+ad.py to list differing arena words).
Result: see gleng_triage.tsv rows imp3:*.
