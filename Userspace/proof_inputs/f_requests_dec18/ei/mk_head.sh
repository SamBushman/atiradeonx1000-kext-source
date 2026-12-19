#!/bin/bash
# head354 cmds for the ei specs (real/sc/rot), cov16 binary, HELPERS = helpers_pagg.tsv (row 914 TIntermTyped__getType)
F="FNFUZZ_FAULT='malloc:1:*AEMAL,malloc:2:*AEMAL,malloc:3:*AEMAL,malloc:4:*AEMAL,malloc:5:*AEMAL,malloc:6:*AEMAL,malloc:7:*AEMAL,malloc:8:*AEMAL'"
: > ei_cmds_head354.tsv
for v in "$@"; do X=""; N="$v"; note="executeInitializer variant $v"; case $v in *:S0) X="FNFUZZ_STUBFN=97b9a170=1aef0:0x0"; N=${v%:S0}; note="$note; FORCED-ARM: parseConstTree stubbed to return 0 (callee stub, same on sc/rot)";; *:S1) X="FNFUZZ_STUBFN=97b9a170=1aef0:0x1"; N=${v%:S1}; note="$note; FORCED-ARM: parseConstTree stubbed to return 1 (callee stub)";; esac
 for m in real sc rot; do R=""; [ $m = rot ] && R="ROTNAME=TPoolAllocator__allocate "
  printf "TParseContext__executeInitializer\t97b9db6c\timp\tTParseContext__executeInitializer\tHELPERS=\$HOME/rung3/fnf_F/d_solver/specs/helpers_pagg.tsv ${R}FNFUZZ_BIN=~/rung3/g181_g1/fnfuzz_stubfn_cov16 $F $X sh ~/rung3/fnf_F/d_solver/specs/solver_run_gcall_h354.sh TParseContext__executeInitializer imp fr_ei_$N.spec ei.data 20 $m\t$note\n" >> ei_cmds_head354.tsv
 done
done
