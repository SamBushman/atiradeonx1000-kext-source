#!/bin/sh
# head354 image-identity gate: install name differs, md5 == e548fc14, 3-trial sc control 0 DT and rot control >0 DT on the recover row.
cd $HOME/rung3/fnf_F || exit 1
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_b27c03f7/sbs/libGLProgrammability.dylib
bad() { echo "GATE FAIL: $1" > d_solver/INVALID_cu; echo "GATE FAIL: $1"; exit 1; }
a=$(otool -D $ST | tail -1); b=$(otool -D $GB | tail -1); [ "$a" = "$b" ] && bad "install name equal"
m=$(md5 -q $GB); [ "$m" = e548fc14be7bbd536c97e0477bb6674a ] || bad "md5 $m"
export BIN=$HOME/rung3/g181_g1/fnfuzz_stubfn_cov8 SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_cu
. ./cmdlib354.sh
g=$(awk -F'\t' '$7=="TParseContext__recover.cu_recover"' cmds_cu.tsv | cut -f5)
nm=TParseContext__recover; mkdir -p d_solver/gate
eval "$(build_cmd "$g" 3 sc)" > d_solver/gate/cu_sc.dig 2>&1; eval "$(build_cmd "$g" 3 rot)" > d_solver/gate/cu_rot.dig 2>&1
nsc=$(grep -ac "^DT" d_solver/out/$nm.sc.out); nrot=$(grep -ac "^DT" d_solver/out/$nm.rot.out)
for e in out err tsv; do mv d_solver/out/$nm.sc.$e d_solver/gate/cu_sc.$e; mv d_solver/out/$nm.rot.$e d_solver/gate/cu_rot.$e; done
[ "$nsc" = 0 ] || bad "sc differs $nsc"; [ "$nrot" -gt 0 ] || bad "rot does not differ"
echo "GATE354 OK md5=$m sc=$nsc rot=$nrot"; rm -f d_solver/INVALID_cu
