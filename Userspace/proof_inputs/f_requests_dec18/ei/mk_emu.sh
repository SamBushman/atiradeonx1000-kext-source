#!/bin/bash
# mk_emu.sh VARIANTS...: emulator cmds
F="FNFUZZ_FAULT='malloc:1:*AEMAL,malloc:2:*AEMAL,malloc:3:*AEMAL,malloc:4:*AEMAL,malloc:5:*AEMAL,malloc:6:*AEMAL,malloc:7:*AEMAL,malloc:8:*AEMAL'"
: > emu_cmds.tsv
for v in "$@"; do X=""; case $v in *:S0) X="FNFUZZ_STUBFN=97b9a170=1aef0:0x0"; v=${v%:S0};; *:S1) X="FNFUZZ_STUBFN=97b9a170=1aef0:0x1"; v=${v%:S1};; esac; printf "TParseContext__executeInitializer\t97b9db6c\timp\tTParseContext__executeInitializer\tFNFUZZ_BIN=x $F $X sh x/solver_run.sh TParseContext__executeInitializer imp fr_ei_$v.spec ei.data 20\tt\n" >> emu_cmds.tsv; done
