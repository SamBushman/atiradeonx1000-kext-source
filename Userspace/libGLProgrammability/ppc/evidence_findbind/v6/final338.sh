# usage: final338.sh SHA   - every #338 gate on the image ~/rung3/us_SHA/sbs/libGLProgrammability.dylib (offsets read from nm); logs d_f_r1/f13/final_SHA/*338*.log; run on the G5 from ~/rung3/fnf_F
SHA=$1; cd $HOME/rung3/fnf_F || exit 1; L=d_f_r1/f13/final_$SHA; mkdir -p $L; O=d_f_r1/f13/g338; I=$HOME/rung3/us_$SHA/sbs/libGLProgrammability.dylib
nm $I > $L/nm.txt
FA=$(grep -a " __ZN12BindingTable31FindAttribBindingLocationByNameEPKc$" $L/nm.txt | awk '{print $1}' | sed 's/^0*//'); FC=$(grep -a " __ZN12BindingTable38FindClientUniformBindingLocationByNameEPKc$" $L/nm.txt | awk '{print $1}' | sed 's/^0*//'); AN=$(grep -a " _AddAtom$" $L/nm.txt | awk '{print $1}' | sed 's/^0*//')
echo "offsets FA=$FA FC=$FC ANCHOR=$AN" > $L/offsets338.txt; [ -n "$FA" ] && [ -n "$FC" ] && [ -n "$AN" ] || { echo "offsets missing" >> $L/offsets338.txt; exit 2; }
sh e4k/gates338.sh $SHA $FA $FC $AN > $L/g338.log 2>&1      # no-match / hit_m / hit_n: real, copy, mismatch
T=$(printf '\t'); printf "#anchor${T}_AddAtom${T}97b85cd8${T}$AN\n181${T}BindingTable__FindAttribBindingLocationByName${T}97bb0f58${T}$FA${T}228${T}pp${T}v\n" > $O/ml_$SHA.tsv
OLD=$HOME/rung3/us_k325/sbs/libGLProgrammability.dylib; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; FZ=$PWD/fnfuzz_F22
export FNFUZZ_ALARM_US=30000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv FNFUZZ_ARENA_KB=512
for n in miss hit bka; do FNFUZZ_MALLOCLOG=1 FNFUZZ_GRAPHSPEC=$O/ml_attr_$n.txt $FZ $O/ml_$SHA.tsv $S $I 100 2>&1 | grep -a "^MLOG" > $L/mlog338_$n.txt
  echo "== class $n (stock = img S, 200 calls; rebuilt = img R, 200 calls)" >> $L/mlog338.log
  awk '/^MLOG /{ i=$2; if($3=="malloc"){m[i]++} else if($3=="free" && $5!="0"){f[i]++} } END{for(i in m) printf "img %s: per call malloc %.2f free %.2f\n", i, m[i]/200, f[i]/200}' $L/mlog338_$n.txt >> $L/mlog338.log; done
unset FNFUZZ_MALLOCLOG; export FNFUZZ_RLOG=1
for SP in glp_findbind_spec glp_findattrib_hit_m glp_findattrib_hit_n; do
  FNFUZZ_GRAPHSPEC=d_f_r1/f13/$SP.txt $FZ $O/ml_old.tsv $S $OLD 600 2>&1 | grep -a "^RLOG img R" | awk '{print $5, $7}' | sort -u > $L/rl_old.txt
  FNFUZZ_GRAPHSPEC=d_f_r1/f13/$SP.txt $FZ $O/ml_$SHA.tsv $S $I 600 2>&1 | grep -a "^RLOG img R" | awk '{print $5, $7}' | sort -u > $L/rl_new.txt
  echo "== $SP: new vs old r3 differing seeds: $(awk 'NR==FNR{o[$1]=$2;next} {t++; if(o[$1]!=$2) n++} END{print n+0, "of", t}' $L/rl_old.txt $L/rl_new.txt)" >> $L/returns338.log
done
unset FNFUZZ_RLOG FNFUZZ_INTERPOSE FNFUZZ_IMPORT_NARGS; export FNFUZZ_ALARM_US=60000000 FNFUZZ_RUNINIT=0 FNFUZZ_BENCH=3000 FNFUZZ_ARENA_KB=512; uptime > $L/load338.txt
for r in 1 2; do for i in S R; do echo "128-bucket miss zzz run $r $(FNFUZZ_ONE=$i:0 FNFUZZ_GRAPHSPEC=d_f_r1/f13/fabench128.txt $FZ $O/ml_$SHA.tsv $S $I 1 2>&1 | grep -a "^BENCH" | cut -c1-90)" >> $L/bench338.log
  for SPEC in ml_attr_direct ml_attr_hit; do echo "$SPEC run $r $(FNFUZZ_ONE=$i:0 FNFUZZ_GRAPHSPEC=$O/$SPEC.txt $FZ $O/ml_$SHA.tsv $S $I 1 2>&1 | grep -a "^BENCH" | cut -c1-90)" >> $L/bench338.log; done; done; done
uptime >> $L/load338.txt; echo FINAL338DONE > $L/done338
