Full regenerated solver set (Dec 18, fork F): 452 REACHED-in-emulator rows. Specs force every path callee (STUBFN) and indirect slot (fnq). Binary: fnfuzz_stubfn_cov3 (FAULT under graph spec); pointer-valued returns will move to cov4 `*TYPE` in a later push.
`run_worthy_cmds.tsv` = rows that pass the emulator self-check (SELF-HIT, `selfcheck_specs.py`). `selfcheck.tsv` = all rows. SELF-MISS rows stay off the G5 until fixed.
"Reached" here is emulator-reached, not real-run coverage.

## SELF-MISS classification (`selfmiss_classified.tsv`, 118 rows)
Classified by SYMPTOM of the emulator self-check only (hypotheses, not root-caused): 62 unmapped access (pointer used beyond modelled nodes / pointer-valued return), 40 returned without the block (path depends on a value the spec cannot set), 7 CPU exception, 6 instruction budget (loopbound), 3 bad fetch. All stay UNREACHED-NOT-RUN; the planned different method: `*TYPE` returns (cov4) for the pointer ones, a per-row look for the rest.

## AddressTempAllocator__getTemporary_97bb9e2c rebuilt SIGSEGV (evidence_getTemporary/)
The earlier SIGSEGV on the rebuilt side was run on `us_d230ada0/glprog` (md5 d485e1f5), the non-sbs image (H's out_INVALID_nonsbs_image). On the sbs image (md5 fbb8ab13), cov4, imp, 4 trials: FAULTHIT malloc call 1 fires in BOTH images (img 0 and img 1), and the result is st=11 on BOTH sides ("4 11 11"). So no rebuilt-only crash: the shared SIGSEGV is the fault value 0x40000800 pointing outside any built node (harness artefact; needs the `*TYPE` form).
