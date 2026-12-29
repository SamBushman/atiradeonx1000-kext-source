# j435 / heap-pointer audit (fork H, Dec 28; coordinator request)

Question: `_gleOptimizeDisplayListCreateHashTable` stock r3 differed 100/100 between g00 and g00rep (e.g. 0x01b01910 vs 0x01b01920). Is that an argv-length heap shift?

Test (job j435_ht_tagshift, rows 22+23 of rr3 gle00_x2, head 6a22a35c, plain real legs, 100 trials, all rc 0):
* h7_f435_hta vs h7_f435_htb (EQUAL-length tags): stock status / r3 / digest / args IDENTICAL in all 100 trials (r3 0x01b012b0 in both). (d43cmp_ht.txt)
* h7_f435_hta vs h7_f435_htcxxxxx (+5 characters): stock st/dg/args identical, r3 differs 100/100: 0x01b012b0 -> 0x01b012c0 (+0x10).
* Rebuilt r3 == stock r3 in every trial of every run.
So the cross-run r3 difference is argv/tag-length dependent (heap base shifts in 16-byte units: +3 and +5 characters both gave +0x10; the shift is quantised by the allocator, not equal to the character delta). Equal-length repeats are identical => the row stays strict (VERIFIED-DIFFERENTIAL); no state change.

Audit of the other first-run/repeat pairs whose tags differ in length (heapaudit.py, heapaudit_pairs.txt; head leg, per trial id):
* 10 of 12 pairs show no r3 difference (cf00, cfc01, cfc02, cf4d, abgr, cf3ei, mp07, mp08, mp09, g05).
* g00/g00rep: only the HashTable row (100 trials, r3 +0x10, digest same).
* fix9 (j412) vs fix9rep (j414), tag +3: r3 differs only as +0x10 on _glVertex4d_Comp (6 trials), _glProgramEnvParameter4dARB_Comp (4), _glProgramEnvParameter4fARB_Comp (5), _glProgramLocalParameter4dARB_Comp (6): every difference is exactly +0x10 (heap pointer, value 0x01b01074 -> 0x01b01084), digest same, rebuilt == stock in each run. j415 (typed rerun) reproduces j414's 0x01b01084 exactly (tag +4 characters, same 16-byte step).
* The other fix9 differences (Fogf/Materialf/Normal3d/PointSize/TexGend/Uniform3fARB_CompExec, ProgramEnv/Local digests) are digest-only with r3 equal; they sit on rows that are RUC / NO-EVIDENCE (not strict credits), several with stock != rebuilt in the differing trials.
Strict rows affected by pointer returns: _glVertex4d_Comp, _gleOptimizeDisplayListCreateHashTable (both VERIFIED-DIFFERENTIAL): their credits compare stock vs rebuilt WITHIN a run, which is stable; no row changed.
