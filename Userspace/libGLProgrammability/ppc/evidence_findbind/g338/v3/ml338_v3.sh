# usage: ml338.sh - malloc/free counts per call for BindingTable__FindAttribBindingLocationByName: stock vs old(k325) / v1(87eef49d) / v2(a1e84f3c), classes miss / hit / _bka-prefixed
cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F22; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; P=d_f_r1/f13; O=$P/g338; mkdir -p $O; T=$(printf "\t")
export FNFUZZ_ALARM_US=30000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv FNFUZZ_ARENA_KB=512
for c in "miss zzz" "hit m" "bka _bka9_q_0"; do set -- $c; sed "s/^  istr 0x00 m|n|zz|color|q$/  istr 0x00 $2/" $P/glp_findattrib_hit_m.txt > $O/ml_attr_$1.txt; done
for V in "old k325 40c30 d220" "v2 a1e84f3c 409f0 cfe0" "v3 bea55b33 409a0 cf90"; do set -- $V; K=$1; SHA=$2
  printf "#anchor${T}_AddAtom${T}97b85cd8${T}$4\n181${T}BindingTable__FindAttribBindingLocationByName${T}97bb0f58${T}$3${T}228${T}pp${T}v\n" > $O/ml_$K.tsv
  for n in miss hit bka; do
    FNFUZZ_MALLOCLOG=1 FNFUZZ_GRAPHSPEC=$O/ml_attr_$n.txt $FZ $O/ml_$K.tsv $S $HOME/rung3/us_$SHA/sbs/libGLProgrammability.dylib 100 2>&1 | grep -a "^MLOG" > $O/mlog338b_${K}_$n.txt
    echo "== class $n, image $K (stock = img S)"
    awk '/^MLOGBEGIN/{ph=0; next} /^MLOGSTART/{ph=1; img=$2; st[img]++; next} /^MLOG /{ if(!ph) next; i=$2; if($3=="malloc"){m[i]++; mb[i]+=$5} else if($3=="calloc"){m[i]++; mb[i]+=$5*$7} else if($3=="free" && $5!="0"){f[i]++; fb[i]+=$9} } END{for(i in m) printf "img %s: trials %d  malloc %d (%.2f/trial) free %d (%.2f/trial)  bytes malloc %d (%.1f/trial)\n", i, st[i], m[i], m[i]/st[i], f[i], f[i]/st[i], mb[i], mb[i]/st[i]}' $O/mlog338b_${K}_$n.txt
  done
done
echo ML338DONE
