# GLEngine plain27 picture, head 11fe9981, GLEngine image md5 3b8fd50237597d654ac73577a2e6cf29 (fork G, Dec 18; data: G5 ~/rung3/gleng_rerun_11fe9981_all/)
Identity gate IDENTITY OK (stock copy /Users/bushmas/rung3/gleng_fz/GLEngine_stockcopy, rebuilt gleng_11fe9981/gleng_link/GLEngine_rebuilt).
Head run (plain27_head.out, 2654 ledger rows, 100 trials each, 267100 trials, rc 0): 6 DIFF, 204 UNINF (every trial ends in a signal in both images), 0 nondeterministic, 3 rows with discarded trials (stock disagreed with itself). The 213 rows (6 + 204 + 3) are excluded from the controls.
Controls on the remaining 2441 rows (245600 trials each): same-copy (stock vs byte copy) 0 differ, 4 UNINF, 0 nondeterministic, RESULT PASS; rot 1945 differ, RESULT FAIL = discriminating. Both rc 0.
The 6 head DIFF rows of the plain27 run:
| row | trials differing | class (source) |
|---|---|---|
| _glePreInitTOC | 100/100 | return register only: stock function is void, r3 0x50001000 vs 0x80000000, digest equal (EVIDENCE_fnfuzz.md section 1) |
| _glGetHistogramParameterfv_Exec | 100/100 | stack-residue slot on the error path (stock 0x48(r1), rebuilt 0x40(r1)) + r3 (EVIDENCE section 7); same family as #350 imp3 residue class |
| _glGetMinmaxParameterfv_Exec | 100/100 | same as Histogram (section 7) |
| _glUniformMatrix4fvARB_Comp | 23/100 | deliberate #310 fix: stock 0x30 per matrix vs rebuilt 0x40, write cursor differs by (count-1)*0x10 (EVIDENCE plain27 note, comp_check_nov30) |
| _glUniformMatrix4fvARB_CompExec | 4/100 | inherits the Comp difference; trial 21 stock fault (st=10) vs rebuilt completes: stock list-record overflow consistent, NOT established |
| _gleColorSubTable | 1/100 (trial 52) | UNCLASSIFIED: stock st=0, rebuilt st=14 (SIGALRM); not re-run with a longer alarm or repeated, so load-induced timeout vs real difference is not established |
UNINF counts: head 204, same-copy control 4 (rot 0 because rot rows differ). The UNINF rows have no informative trial and are not closed by this run.

## Reconciliation of the "17" (corrected Dec 18 22:40: my earlier statement that ctx30 controls were not run on this head was wrong)
17 = 6 (plain27 head) + 8 (ctx30 head) + 3 (imp3 default head); the three sweeps run on the same image 3b8fd502. No overlap between the sweeps' DIFF names.
- plain27 (2654 rows): 6 DIFF, 204 UNINF, 3 discarded-trial rows (_gleFloatFilter3, _gleMap2Texture2fLoad, _gleMap2Vertex3fLoad). Controls on 2441 rows: same 0 differ / 4 UNINF PASS, rot 1945 differ.
- ctx30 (561 rows): 8 DIFF (_gleTextureImagePut_Slow 4/100 timeout class, _glepUnloadRenderers 100/100 void return, _gleImagingUnpackData 100/100, _gleImagingPackData 98/100, _gleConvolutionFilter1D 24/100, _gleConvolutionFilter2D 33/100, _gleSeparableFilter2D 28/100, _gleGenerateMipmapData 1/100), 146 UNINF, 0 discarded. Controls (ledger rows after excluding 154): same 407 rows, 41000 trials, 0 differ, 3 UNINF; rot 227 differ. (dir gleng_rerun_11fe9981_ctx30/)
- imp3 default (185 rows): 3 DIFF (_glePPParse 2/100, _gleClearPipelineProgram 1/100, _glLinkProgramARB_Exec 6/100: the #350/#354 stack-residue and wild-store classes), 14 UNINF. Controls: rot 173 differ (discriminating); same-copy first run used the rebuilt data table (invalid), redo with the stock table running.
The ctx30 imaging DIFF rows (UnpackData, PackData, Convolution1D/2D, SeparableFilter2D) are still unclassified; _gleColorSubTable calls _gleImagingUnpackData with a huge count (see below).
## NOT CLOSED rows for H: gleng_not_closed_rows.tsv (sweep, kind, name): 384 rows = 6+8+3 DIFF, 204+146+14 UNINF, 3 discarded.

## _gleColorSubTable (plain27 DIFF, trial 52) - classified Dec 18 22:35 G5 clock
Trial 52 run alone, each side twice, alarm 60 s, no stack fill (csub_long/, G5 gleng_classify_11fe9981/csub_long): all four runs terminate in about 2 s wall time (including process start), status 0, digest f2d6a807 on both sides (also equal to the earlier classify run's digest); stock r3 0x32f9, rebuilt r3 0x3d1fae40 (the function is void, the return register is leftover; same class as section 1 of EVIDENCE_fnfuzz.md). The loop (pixelCount 0x28081773 in _gleImagingUnpackData) therefore terminates identically on both sides. The sweep's one differing trial was a 3 s alarm landing on this ~2 s job under load: the side that hit it flipped between runs (earlier classify run: stock st=14, rebuilt st=0; sweep: stock st=0, rebuilt st=14) and the stock-vs-byte-copy control also differs once. Class: load-dependent timeout (as _gleTextureImagePut_Slow) plus void return register. Row stays NOT CLOSED with this note; the inherited _gleImagingUnpackData classification is still open.
