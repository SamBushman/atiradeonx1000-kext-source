#!/bin/sh
# IMAGE-IDENTITY GATE (fork H, Dec 18). gate.sh ROW ADDR TYPE CMD... : aborts (writes d_solver/INVALID) unless
#  (a) rebuilt install name != stock install name, (b) rebuilt image md5 == declared identity (DECL_MD5), (c) 3-trial smoke on the first row: stock-copy control 0 DT lines, rotated control >0 DT lines.
cd $HOME/rung3/fnf_F || exit 1
ST=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; GB=${GB:-$HOME/rung3/us_d230ada0/sbs/libGLProgrammability.dylib}
DECL_MD5=${DECL_MD5:-fbb8ab1328aed456d4f62cae65eb6725}
bad() { echo "GATE FAIL: $1" > d_solver/INVALID; echo "GATE FAIL: $1"; exit 1; }
a=$(otool -D $ST | tail -1); b=$(otool -D $GB | tail -1); [ "$a" = "$b" ] && bad "install name of rebuilt == stock ($a)"
m=$(md5 -q $GB); [ "$m" = "$DECL_MD5" ] || bad "rebuilt md5 $m != declared $DECL_MD5"
read row addr typ nm gcmd < gate_row.tsv; export SPECDIR=$HOME/rung3/fnf_F/d_solver/specs_regen; c2=$(echo "$gcmd" | sed 's#FNFUZZ_BIN=[^ ]* ##; s#solver_run_d230.sh#solver_run_d230s.sh#; s# 20$# 3#')
mkdir -p d_solver/gate; export O=d_solver/out
eval "$c2 sc" > d_solver/gate/sc.dig 2>&1; eval "$c2 rot" > d_solver/gate/rot.dig 2>&1
nsc=$(grep -ac "^DT" d_solver/out/$row.sc.out); nrot=$(grep -ac "^DT" d_solver/out/$row.rot.out)
[ "$nsc" = 0 ] || bad "stock-copy control differs ($nsc)"; [ "$nrot" -gt 0 ] || bad "rotated control does not differ"
echo "GATE OK a=$a md5=$m sc=$nsc rot=$nrot"; rm -f d_solver/INVALID; for e in out err tsv; do rm -f d_solver/out/$row.sc.$e d_solver/out/$row.rot.$e; done
