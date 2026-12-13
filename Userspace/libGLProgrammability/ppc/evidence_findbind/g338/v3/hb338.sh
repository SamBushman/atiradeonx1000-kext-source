# usage: hb338.sh SHA KEY - hit-path benchmark (lookup 'm' finds _bka3_m_1 in a 1-bucket attribute table): stock vs old(k325) and vs SHA image; no interposer
cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F22; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; O=d_f_r1/f13/g338
export FNFUZZ_ALARM_US=60000000 FNFUZZ_STACKFILL=0 FNFUZZ_RUNINIT=0 FNFUZZ_BENCH=3000 FNFUZZ_ARENA_KB=512
uptime
for r in 1 2; do for V in "old k325 old" "$2 $1 $2"; do set -- $V; K=$1; SHA=$2; echo "== hit bench run $r image $K"; for i in S R; do FNFUZZ_ONE=$i:0 FNFUZZ_GRAPHSPEC=$O/ml_attr_hit.txt $FZ $O/ml_$3.tsv $S $HOME/rung3/us_$SHA/sbs/libGLProgrammability.dylib 1 2>&1 | grep -a "^BENCH"; done; done; done
uptime; echo HB338DONE
