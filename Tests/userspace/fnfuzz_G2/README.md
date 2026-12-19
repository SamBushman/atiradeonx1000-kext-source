# fnfuzz G2 / G2_cov: F344b and the proof_h cov build plus four trial-shaping switches (fork G, Dec 19)

Built on the G5 (`gcc-7 -std=gnu99 -O1 -w ... -ldl`) from `patch_argset.py <base.c> <out.c>` applied to a base source:
* G2     = `~/rung3/fnf_F/fnfuzz_F344b.c` (md5 fd94627d195bfb63caefb4bed65f66b0) + patch
* G2_cov = `~/rung3/proof_h/cov/fnfuzz_cov.c` (md5 c627b7172e7ac7a95eb215677e21b5b7, the source of the H cov binary `fnfuzz_cov` md5 2c4b2106c50718079fe2c91e2dec3631) + patch

Switches (all unset = the base binary's behaviour; they change what a trial IS, so any result produced with them must name the binary md5):
* `FNFUZZ_ARGSET="idx:hex,hex,..;idx:.."` : after the argument words are generated, integer argument `idx` (0..7) is replaced by a seeded pick from the list (rnd32 stream, identical for stock and rebuilt of a trial). Before the LISTCTX ctx (`ia[0]`) is installed, so it never overrides param 0.
* `FNFUZZ_STACKSET=idx:hex` : one caller-stack word (9th+ integer argument, `sa[idx]`) is set.
* `FNFUZZ_TWICE=1` : the function is called once with the trial's arguments (same ctx, same arena, result ignored) before the measured call, so the function sees state stored by a first call (e.g. the `free()` of a previously stored filter buffer). Coverage (covout) counts entries of both calls.
* `FNFUZZ_CTXPOKE="off:val,.."` (hex) : bytes written into the LISTCTX ctx after it is built (offset < 0x8000).
Ledger rule for a same-copy control: the `#anchor` line must be `#anchor _gliAttachDrawable <stock> <stock>` (both offsets the stock one) AND each row's rebuilt offset the stock offset; keeping the rebuilt anchor makes the copy side call a wrong address (the Dec 19 imaging control failure).

Binary identity of each evidence set (`~/rung3/gleng_imaging_validenum/<dir>/binary_md5.txt`):
| dir | binary | md5 | switches present |
|---|---|---|---|
| v1, v2 | fnfuzz_G_argset (F344b + ARGSET) | 7795c07ea288f44fd367fda2ddb77b5f (v1), f1db8f21497400cfc8818d7cf181c86f (v2: + STACKSET) | ARGSET (v2 also STACKSET) |
| v3, v3b | fnfuzz_G_cov (proof_h cov + ARGSET/STACKSET) | 4da31513885a272423d3b2c975d7c343 | ARGSET, STACKSET (no TWICE) |
| v4, v4p, v5 | fnfuzz_G2_cov | 0fa7d8fa7b5a53899e1cf390772cf733 | ARGSET, STACKSET, TWICE (no CTXPOKE) |
| v6 | fnfuzz_G2_cov final | 8446c6deb786bb44c966cec54420a215 | all four |
(final `fnfuzz_G2` non-cov md5 c42e6405d5e008427a2fef5f80e235a7.) The five imaging rows' closure evidence = v4 (rows 1D/2D/Separable: head, same-copy, fills, covout), v4p (Pack/Unpack: same set), v5 (rot controls for all five), v6 (Pack/Unpack flag-block coverage). v1-v3b are superseded diagnostic steps.
