#!/bin/sh
# fork G, Dec 28: head-image (076704cf, symbol _PPStreamChunkGetStream at 0x9b80) gdb catch of the const-address fault, same recipe as evidence/d29_gdb_dec19 (solver_run_gcall_f360_gdb.sh, gdb_d29.cmds), head side (FNFUZZ_ONE=R:T). Run ON THE G5 by H (native). usage: sh run_gdb_head_chunkgetstream.sh SPECNAME(fr_m2_chunk_c2_k1|fr_m2_chunk_c3_k12) [TRIAL=0]
ulimit -u 280; export PATH=/usr/local/bin:$PATH
SP=$1; T=${2:-0}; D=$HOME/rung3/gld6/chunkgs_head; mkdir -p $D
BIN=${FNFUZZ_BIN:-$HOME/rung3/g181_g1/fnfuzz_stubfn}   # the d29 recipe default; use the binary the m2c run used if different
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=$HOME/rung3/us_f7e3be71/glprog/libGLProgrammability.dylib   # head of record 076704cf
cd $HOME/rung3/fnf_F || exit 1
export FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=2 FNFUZZ_ALARM_US=3000000 FNFUZZ_ARENA_KB=512
export FNFUZZ_GRAPHSPEC=$HOME/rung3/fnf_F/d_solver/specs/$SP.spec
FNFUZZ_ONE=R:$T gdb -batch -x $D/gdb_head_076.cmds --args $BIN $D/head076_real.tsv $ST $GB 20 _PPStreamChunkGetStream > $D/$SP.R$T.gdb 2>&1
grep -a 'at 0x\|signal\|KERN\|^pc\|^r2\|^r9\|=>\|lwz' $D/$SP.R$T.gdb | head -20
