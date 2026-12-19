# cov17big2 (Dec 19, H) -- NOT built from this repo
The harness with the raised arena cap is built on the G5 by applying two edits to the real G5 `fnfuzz_stubfn_cov17.c` (03:04 build, with FNFUZZ_CFDEREG):
1. add `#define ARENA_CAP 0x500000u` next to `#define ARENA_MAX 0x80000u` (ARENA_MAX stays for the static FNFUZZ_VERBOSE buffers);
2. in the `FNFUZZ_ARENA_KB` check use `kb * 1024u <= ARENA_CAP && (kb * 1024u <= ARENA_MAX || !getenv("FNFUZZ_VERBOSE"))`, message `FNFUZZ_ARENA_KB must be 128..5120 (128..512 with FNFUZZ_VERBOSE)`.
Link with `PATH=/usr/local/bin:/usr/local/opt/ld64/bin:/usr/local/opt/gcc7/bin:$PATH` (ld64 rule); shipped cov17 md5 is c6c4a6f9c687102ae0343ac3ede88107 (the earlier ee04cc8d in README.md was an older build). H verified parity (AT/DT md5 identical for shipped cov17, a plain rebuild and cov17big2 on two rows).
