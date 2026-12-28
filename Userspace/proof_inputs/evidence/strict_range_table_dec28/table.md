# Strict-count range table (fork H, Dec 28): 2659 at 3e5c9a4a8 -> current HEAD

Generator-printed counts; rows are from diffing PROOF_LEDGER.tsv between consecutive commits.

| push | job | strict after (delta) | row | prior -> new |
|---|---|---|---|---|
| ec2809622 | j362 | 2664 (+5) | GLDriver OpcodeSetup__mode8 | COVERED-CONTROLS-PENDING -> VERIFIED-DIFFERENTIAL |
| ec2809622 | j362 | 2664 (+5) | GLDriver OpcodeSetup__mode5 | COVERED-CONTROLS-PENDING -> VERIFIED-DIFFERENTIAL |
| ec2809622 | j362 | 2664 (+5) | GLDriver TempValue__ctor_124938 | COVERED-CONTROLS-PENDING -> VERIFIED-DIFFERENTIAL |
| ec2809622 | j362 | 2664 (+5) | GLDriver TempValue__ctor_124e04 | COVERED-CONTROLS-PENDING -> VERIFIED-DIFFERENTIAL |
| ec2809622 | j362 | 2664 (+5) | GLDriver R300VMachineAssembler__vslot44_endLoopBody | COVERED-CONTROLS-PENDING -> VERIFIED-DIFFERENTIAL |
| 951dd4f2e | j363 | 2668 (+4) | GLEngine _glColor4_ListExec | COVERED-CONTROLS-PENDING -> VERIFIED-DIFFERENTIAL |
| 951dd4f2e | j363 | 2668 (+4) | GLEngine _glCallList_ListExec | COVERED-CONTROLS-PENDING -> VERIFIED-DIFFERENTIAL |
| 951dd4f2e | j363 | 2668 (+4) | GLEngine _glFrustum_ListExec | COVERED-CONTROLS-PENDING -> VERIFIED-DIFFERENTIAL |
| 951dd4f2e | j363 | 2668 (+4) | GLEngine _glRotateXYZ_ListExec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 74998cd61 | j360 | 2668 (+0) | GLEngine _glPopMatrix_ListExec | NO-EVIDENCE -> NOT-ESTABLISHED |
| 6750d5859 | j360 | 2671 (+3) | GLEngine _glPopMatrix_ListExec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 6750d5859 | j360 | 2671 (+3) | GLEngine _glLoadIdentity_ListExec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 6750d5859 | j360 | 2671 (+3) | GLEngine _glLoadTransposeMatrixf_ListExec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| d31091cd2 | j361 | 2677 (+6) | GLEngine _glEvalCoord2d_ListExec | NO-EVIDENCE -> VERIFIED-DIFFERENTIAL |
| d31091cd2 | j361 | 2677 (+6) | GLEngine _glEvalPoint1_ListExec | NO-EVIDENCE -> VERIFIED-DIFFERENTIAL |
| d31091cd2 | j361 | 2677 (+6) | GLEngine _glEvalPoint2_ListExec | NO-EVIDENCE -> VERIFIED-DIFFERENTIAL |
| d31091cd2 | j361 | 2677 (+6) | GLEngine _glFogfv_ListExec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| d31091cd2 | j361 | 2677 (+6) | GLEngine _glHint_ListExec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| d31091cd2 | j361 | 2677 (+6) | GLEngine _glEndQuery_ListExec | NO-EVIDENCE -> VERIFIED-DIFFERENTIAL |
| bf1d0dd5b | j361 | 2680 (+3) | GLEngine _glMaterialfv_ListExec | NO-EVIDENCE -> VERIFIED-DIFFERENTIAL |
| bf1d0dd5b | j361 | 2680 (+3) | GLEngine _glPixelTransferf_ListExec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| bf1d0dd5b | j361 | 2680 (+3) | GLEngine _glPNTrianglesiATIX_ListExec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| a4360f696 | j303-j307 | 2682 (+2) | GLDriver pairIndex | NO-EVIDENCE -> VERIFIED-DIFFERENTIAL |
| a4360f696 | j303-j307 | 2682 (+2) | GLDriver Arena__allocZeroed | COVERED-CONTROLS-PENDING -> VERIFIED-DIFFERENTIAL |
| 883380c29 | j359 | 2683 (+1) | libGLProgrammability TPPStreamCompiler__getPosition | COVERED-CONTROLS-PENDING -> VERIFIED-DIFFERENTIAL |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glAlphaFunc_Exec | NO-EVIDENCE -> VERIFIED-DIFFERENTIAL |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glGenTextures_Exec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glEndNoMat_Exec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glFlushRender_Exec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glGenProgramsARB_Exec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glCullFace_Exec | NO-EVIDENCE -> VERIFIED-DIFFERENTIAL |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glEndList_Exec | NOT-ESTABLISHED -> PROVEN-SEMANTIC |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glEvalMesh1_ListExec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glFinishFenceAPPLE_Exec | NOT-ESTABLISHED -> PROVEN-SEMANTIC |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glGenRenderbuffersEXT_Exec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glGenFramebuffersEXT_Exec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glMapGrid1f_Exec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glMapGrid1d_Exec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glMapGrid2f_Exec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glLineStipple_Exec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glDrawElements_STD_Exec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glDrawElements_Exec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glDrawRangeElements_VBO_Exec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glGenVertexArraysEXT_Exec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glDisableVertexAttribARB_Exec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 7a7df68f8 | j354 | 2704 (+21) | GLEngine _glGetVertexAttribPointervARB_Exec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| f5d9e7ba1 | gleng_h7_f369_bva | 2705 (+1) | GLEngine _glBindVertexArrayEXT_Exec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| e40375e0c | gleng_h7_f370_dl | 2706 (+1) | GLEngine _glDeleteLists_Exec | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| ed3641f79 | gleng_h7_f370_vl | 2707 (+1) | GLEngine _gleVtxLightFastRGBABackPtr | NOT-ESTABLISHED -> VERIFIED-DIFFERENTIAL |
| 449e4b2b0 | gleng_h7_f371_pa | 2708 (+1) | GLEngine _glColor3_ListExec | COVERED-CONTROLS-PENDING -> VERIFIED-DIFFERENTIAL |
| 387c715e8 | gleng_h7_f371_pb | 2709 (+1) | GLEngine _glOrtho_ListExec | COVERED-CONTROLS-PENDING -> VERIFIED-DIFFERENTIAL |
| 95cc04c94 | j372 | 2710 (+1) | GLDriver R300VMachineAssembler__vslot46_leaveLoop | RETURN-UNCOMPARED-NO-CONSUMER -> VERIFIED-DIFFERENTIAL |
| 578693275 | D43: | 2709 (-1) | GLEngine _glGenVertexArraysEXT_Exec | VERIFIED-DIFFERENTIAL -> NOT-ESTABLISHED |

## Gate summary for pushes moving >=5 rows (min over the strict-gaining and passing rows of the run, from gle_eval.py output; all legs rc 0, real DT 0, same-copy DT 0)
| push | job | rows moved | min stock-normal | min rot both-normal | coverage | ledger return types |
|---|---|---|---|---|---|---|
| ec2809622 | j362 | 5 | 55 (endLoopBody; others 100) | 27 (endLoopBody; others 100) | 100% of true-extent blocks every trial (2/2, 3/3, 3/3, 4/4) | i |
| d31091cd2 | j361 chunk 01 | 6 | 74 | 74 | 2/2 blocks every trial | i |
| 7a7df68f8 | j354 (chunks 00/01/02, partner 64220) | 21 (1 later reverted) | 44 (AlphaFunc; column printed by gle_eval, AlphaFunc 200 = two modes) | 21 (DrawElements_Exec) | full blocks every trial (11/11 ... 4/4, 18/18) | i: CullFace, EvalMesh1; d: AlphaFunc; v: the other 18 (ret_need '-') |
Pushes of 3-4 rows (j363, j360, j361/02): min stock-normal 26/49/100, min rot both-normal 26/49/100, full blocks, typed i.

## Explicit flags
1. Strict gains resting on a typed-v run (ret_need says '-', i.e. r3/f1 not defined by stock; generator ret_need gate accepts): 18 rows of 7a7df68f8 (j354): GenTextures, EndNoMat, FlushRender, GenProgramsARB, EndList, FinishFenceAPPLE, GenRenderbuffersEXT, GenFramebuffersEXT, MapGrid1f, MapGrid1d, MapGrid2f, LineStipple, DrawElements_STD, DrawElements, DrawRangeElements_VBO, DisableVertexAttribARB, GetVertexAttribPointervARB, plus GenVertexArraysEXT (reverted in 578693275). G audited these against ret_need.tsv (Dec 28 09:41): typing ok. No other push in the range rests on a typed-v run (RETURN-UNVERIFIED disclosure unchanged at 423).
2. Carried-over coverage: 883380c29 (j359 getPosition): numeric legs (stock-normal, rot) are from j350, coverage from j359; both under the SAME credited spec b54fe9db and image sbs 17b6fbb0, listing typed i, but they are two separate runs. No other push uses carried coverage.
3. D43-like (stock result may differ between plain and COVBLOCKS legs): GenVertexArraysEXT reverted (578693275). The same Gen* family credited in 7a7df68f8 and NOT checked for plain-vs-COVBLOCKS stock identity: GenTextures, GenProgramsARB, GenRenderbuffersEXT, GenFramebuffersEXT (j354 used one arena, 320). D43 text only names GenLists and GenVertexArraysEXT; these four are listed here for G to decide, I have not changed them.
4. Strict-count deltas: none moved by a hand edit; every move is a PROOF_LEDGER.tsv diff above. 74998cd61 (+0) is a NO-EVIDENCE -> NOT-ESTABLISHED step in the j360 ingest; its follow-up 6750d5859 is the strict move.
