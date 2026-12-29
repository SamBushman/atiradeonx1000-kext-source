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

## Coordinator rulings (Dec 29, after c60c5dcb5)
(1) Disclosure count added to the generator and scoreboard (no demotion): strict rows whose credit rests on typed-d runs: 53 (GLDriver 1, GLEngine 52); of which every typed credit run is d: 49 (GLDriver 1, GLEngine 48).
(2) Per-trial f1 values or raw bits are NOT recorded in this run's outputs (AT/DT lines print r3 and the digest only; no FNFUZZ_TRIALLOG / RETDUMP set; grep for "f1=" in head/same/rot.out finds nothing). Whether stock and head f1 are bit-identical in the 300 mode-1 trials of the two Vertex/Attrib4N*v rows, and the maximum relative difference, therefore cannot be computed from this evidence: all that is known is that they agree within the 1e-5 relative tolerance (or are bit-equal / both NaN) in all 300 mode-1 compares of the head leg.
(3) Nusv has no f1-only control trial of its own (see above).
(4) Asked G whether a bitwise-f1 harness variant exists (binaries are not rebuilt by H).

## j532 knob-off control (Dec 29 04:5x; coordinator ruling: NOT a passing byte-level control)
Binaries: G f1bits builds fnfuzz_cov_f1bits a4a73884 / fnfuzz_F344b_f1bits 9a349d5d, knob OFF, same ledger/spec/blocks/image as j518, tags h7_f532_gleng7_f1off_i_{a,b}.
Verdict-level match with j518 (h7_f518_gleng7_i_a): head 0 DT, same 0 DT, rot the same 2270 DT trials (same set of row/trial/mode). Knob-off a vs b byte-identical on head/same/rot.
NOT byte-level: per-trial arena digests (dg=) differ from j518 for 6 of 7 rows (only _gleIsIndex identical); one rot trial differs beyond the digest (_glRasterPos4fv_Comp trial 223: rebuilt st=11 in the f1off run vs st=0 in j518; DT in both). Stock and rebuilt digests agree within each run, so a stock-vs-head bit comparison within one binary is internally valid, but the f1bits binary does not reproduce the deployed fnfuzz_cov / F344b behaviour exactly. Cause not established (G asked).
G's explanation of the digest/layout difference: Userspace/evidence_324/f1bits_dec29/KNOBOFF_NOTE.md (G commit 7ce0b960a, md5 a06db8ba22a6cc406a4601489dd12a04): static analysis only; f1bits patch adds one static/getenv/return line and does not touch the arena or digest; layout differs because of the build (e.g. _gs_q0 at 0xb7c0 deployed cov, 0xb7e0 unpatched rebuild, 0xb6e0 f1bits cov); `fnq 0x4884 0 0 1` writes the harness address gs_q0 into ctx+0x4884 which is hashed raw (only _gleIsIndex, no spec, matches); trial 223 flip is consistent with layout but not proven. Coordinator GO Dec 29 for the decisive control: j536 (knob-off repeat h7_f536_gleng7_f1off2_i_a; third layout orig_cov 8b341b87 / orig_F344b caf16bdd, h7_f536_gleng7_orig_i_a). Table of trial-223 outcomes across layouts to be added when j536 lands.
