# f1 comparison check for typed-d rows (fork H, Dec 29; coordinator request after G audit of 4d2a05534)
Rows: _glVertexAttrib4NubvARB_Exec, _glVertexAttrib4NusvARB_Exec (typed d in run h7_f518_gleng7_i_{a,b}).

## What the harness does (source)
Binaries recorded in the run's .legs files: head leg fnfuzz_cov md5 2c4b2106c50718079fe2c91e2dec3631, same/rot legs fnfuzz_F344b md5 1d1160c37beaefadfd963dc206694cbb (both md5s re-read on the G5 now). Sources compared: Tools/userspace/fnfuzz_cov/fnfuzz_cov.c (md5 7f4774c9), fnfuzz_F344b.c (fd94627d), and fnfuzz_stubfn_cov17.c (831c4da0); I did not rebuild a binary from source, I read that all three carry the identical comparator.
`same(a,b,'d')`: status class equal; if both exited normally, arena digest equal; then f1 compared: bitwise equal (a->f1 == b->f1) OR both NaN OR |x-y| <= 1e-5 * max(1, |x|, |y|). So f1 is compared NUMERICALLY with a 1e-5 relative tolerance (plus bitwise equality), not purely bitwise; differences below that tolerance are not detected.
A typed-d row runs each trial twice: mode 0 compares status/digest with the return ignored ('v'), mode 1 compares status/digest AND f1 ('d') (trial count 2 x 300 = 600).
The AT/DT lines print r3 only (not f1), which is why G could not see f1 in the lines.

## Control: an f1-only mismatch is detected
Rot leg (F344b), _glVertexAttrib4NubvARB_Exec: 154 mode-1 DT trials; 18 of them have BOTH sides status 0 with equal r3 AND equal arena digest (e.g. trial 19, 23, 57: `stock st=0 r3=00000000 dg=9b34f0f4 | rebuilt st=0 r3=00000000 dg=9b34f0f4`). Such a trial can only have been flagged by the f1 compare, so an f1-only difference is detected. rot_a.out.gz holds the full leg (md5 of the raw file on G5 identical for a and b).
_glVertexAttrib4NusvARB_Exec: its rot DT trials all differ in digest as well (0 f1-only trials), so the control for that row rests on the shared comparator code, not on its own trials.
Head and same legs: 0 DT in either mode for both rows (300 mode-1 compares each, f1 within tolerance or bitwise equal).
Caveat kept in the disclosure: tolerance 1e-5 relative.
