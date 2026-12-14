cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F21; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; B=$HOME/rung3/us_0b49b253/sbs/libGLProgrammability.dylib; O=d_f_r1/f13/ctl3
export FNFUZZ_ALARM_US=30000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv FNFUZZ_ARENA_KB=512
for n in zzz gl_x mvp br; do FNFUZZ_MALLOCLOG=1 FNFUZZ_GRAPHSPEC=d_f_r1/f13/ml_$n.txt $FZ $O/ub_one.tsv $S $B 100 2>&1 | grep -a "^MLOG" > $O/mlog336_$n.txt
 echo "== lookup $n: per image, per trial malloc / free(non-null) / bytes malloc'd / bytes freed (after table build)"
 awk -v nm=$n '/^MLOGBEGIN/{ph=0; next} /^MLOGSTART/{ph=1; img=$2; st[img]++; next} /^MLOG /{ if(!ph) next; i=$2; if($3=="malloc"){m[i]++; mb[i]+=$5} else if($3=="calloc"){m[i]++; mb[i]+=$5*$7} else if($3=="free" && $5!="0"){f[i]++; fb[i]+=$9} } END{for(i in st) printf "img %s: trials %d  malloc %d (%.2f/trial) free %d (%.2f/trial)  bytes malloc %d freed %d live %d (%.1f/trial)\n", i, st[i], m[i]+0, m[i]/st[i], f[i]+0, f[i]/st[i], mb[i]+0, fb[i]+0, mb[i]-fb[i], (mb[i]-fb[i])/st[i]}' $O/mlog336_$n.txt
done
echo MLDONE
