#!/bin/sh
# fork G Dec 19: allocate catch-frame row, same-copy control + real head, malloc faulted to NULL on call 1 (operator new then throws bad_alloc itself through the image's own unwinder to allocate's pad 97c17508), LISTDIFFS + IMPDUMP
cd $HOME/rung3/glp354; export FNFUZZ_FAULT=malloc:1:NULL COVBIN=fnfuzz_stubfn_cov17 CF_X=1
for m in sc real; do CATCH_ENV=FNFUZZ_ENDON=__Unwind_Resume ./catch3.sh g1$m $m 20 none | head -3 | cut -c1-330; done
