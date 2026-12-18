# glReadPixels clobber, real G5 run (G's glwindow_a_repro.sh, Dec 18 10:02, plain ssh, real GL, X1900)
OUT_<set>.txt = the first (detector v1) output; it flagged ABI-legal words, read it with the table below. loaded_<set>.txt = installed set proof.
Changed words per set (count of the 6 cases per build; `*` = >= sp+56):
| off | stock | gl2 | head352 |
|---|---|---|---|
| sp+4 | 0 | 2 | 0 |
| sp+8, +28..+52 | all 6 | all 6 | all 6 | (ABI-legal: LR, r4..r10 homes)
| sp+56 (0x38) * | 0 | 6 (all 3 builds) | 0 |
| sp+60 (0x3c) * | 0 | 1 (gcc-7 builds) | 0 |
| sp+76 (g7O0) / sp+92 (g40O0) | 6 | 6 | 6 | (the repro's own loop counter)
head352 == stock offset-by-offset; gl2 writes the caller's words 9/10 (the #351 symptom). Repro v2 (perf-p2 18ba5f5d) classifies by this rule; rebuilt binaries ~/rung3/perf_p2/repro2 on the G5 (not run yet).
GL_VERSION: stock 1.5, gl2/head352 2.1 (expected, 2.1 backport).
