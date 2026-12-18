Smoke Dec 18 08:20 (G5 busy with H s7 fuzz, numbers NOT usable): installed gl2 set, no swap.
visit1.txt = one perf_p2_run.sh visit at 20 iterations, 5 s wall, 4 programs rc=0, 42 METRIC lines, IMAGE lines present.
glcount.txt = interposer on perf_p2_lookup_smoke: uniform 200/100 nf, attrib 200/100 nf, cglflush=10, as expected.
FINDING: binaries built with gcc-7 (-O0/-O1) get caller locals zeroed by glReadPixels (driver writes into the caller parameter area / frame); /usr/bin/gcc 4.0.1 is fine. Build script now defaults to /usr/bin/gcc. Not yet compared on stock.
