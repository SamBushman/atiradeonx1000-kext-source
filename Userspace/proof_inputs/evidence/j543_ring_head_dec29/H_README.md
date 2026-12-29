# j543: native plain typed-d rot-ring a/b on head 6a22a35c (fork H, G5 Dec 29 05:40-05:58)
Inputs: G e053e34ef ledger_rotring_d3.tsv (3b447d33), blocks_rotring_d3.tsv (1127d147); retchk ok, addrchk 5 rows 0 mismatch on 6a22a35c; deployed binaries (typed-d f1 compare keeps the 1e-5 relative tolerance); 300 trials, tags h7_f543_ring_d_a/_b, single hand launch pid 4766 (parent cap note: 6th live parent, accepted by coordinator). a/b byte-identical on head, same, rot (rc 0,0,0). Harness RESULT line per leg is FAIL (TexGeni DT rows).
Eval (gle_eval.py): row, trials, realDT, stock0, sameDT, rotDT, rotboth, blocks:
- _glTexGeni_Comp 300 2 38 4 300 37 3/3 FAIL (real DT 2, same DT 4)
- _gleHalfFloatToFloat 300 0 300 0 287 37 11/11 PASS (partner, not credited per coordinator)
- _gleLightExponentPow 300 0 43 0 290 33 6/6 PASS (credit candidate)
- _gleGetFrac 300 0 300 0 300 31 4/4 PASS (partner, not credited)
_glTexGeni_Comp: trial 173 (args 50039420 500098d0 1fffffff 80000000 4): stock dg c4ac9f2d vs rebuilt 8264e4f7 on head; stock dg c4ac9f2d vs stock-copy 72225d1a in the same-copy leg, i.e. stock vs its own copy disagree = nondeterministic digest; trial 145 same-copy leg: stock st=14 (SIGALRM) vs copy st=0. See DT_head.txt, DT_same.txt. Classification requested from G; no credit, no demotion.
The j537 (0 real DT) vs j543 (2) difference comes from different trial sets (different ledger ids/seeds and ring), expected.
