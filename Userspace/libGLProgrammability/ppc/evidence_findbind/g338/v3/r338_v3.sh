# usage: r338.sh - #338 criterion 4 (return values equal to the current rebuilt k325 for 600 trials per spec) and criterion 2 (match not slower than stock; hit bench)
cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F22; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; P=d_f_r1/f13; O=$P/g338
OLD=$HOME/rung3/us_k325/sbs/libGLProgrammability.dylib; NEW=$HOME/rung3/us_bea55b33/sbs/libGLProgrammability.dylib
export FNFUZZ_ALARM_US=5000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv FNFUZZ_ARENA_KB=512 FNFUZZ_RLOG=1
for SP in glp_findbind_spec glp_findattrib_hit_m glp_findattrib_hit_n; do
  FNFUZZ_GRAPHSPEC=$P/$SP.txt $FZ $O/ml_old.tsv $S $OLD 600 2>&1 | grep -a "^RLOG img R" | awk '{print $5, $7}' | sort -u > $O/rl_old.txt
  FNFUZZ_GRAPHSPEC=$P/$SP.txt $FZ $O/ml_v3.tsv $S $NEW 600 2>&1 | grep -a "^RLOG img R" | awk '{print $5, $7}' | sort -u > $O/rl_v2.txt
  echo "== $SP: rebuilt-v3 vs rebuilt-old r3 per trial: $(wc -l < $O/rl_old.txt) / $(wc -l < $O/rl_v2.txt) distinct (seed,r3); differing seeds: $(awk 'NR==FNR{o[$1]=$2;next} {t++; if(o[$1]!=$2) n++} END{print n+0, "of", t}' $O/rl_old.txt $O/rl_v2.txt)"; echo "   r3 values (count): $(awk '{print $2}' $O/rl_v2.txt | sort | uniq -c | sort -rn | head -4 | tr '\n' ' ')"
done
unset FNFUZZ_RLOG FNFUZZ_INTERPOSE FNFUZZ_IMPORT_NARGS; export FNFUZZ_ALARM_US=60000000 FNFUZZ_RUNINIT=0 FNFUZZ_BENCH=3000
uptime
for r in 1 2; do for V in "old $OLD ml_old" "v3 $NEW ml_v3"; do set -- $V; for SPEC in ml_attr_direct ml_attr_hit; do for i in S R; do echo "$SPEC run $r image $1 $(FNFUZZ_ONE=$i:0 FNFUZZ_GRAPHSPEC=$O/$SPEC.txt $FZ $O/$3.tsv $S $2 1 2>&1 | grep -a "^BENCH" | cut -c1-90)"; done; done; done; done
uptime; echo R338DONE
