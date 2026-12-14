# usage: mlogLong.sh SHA - malloc/free per call vs stock for long names (utab spec, ledger ctl3/ub_one.tsv, relative offsets), per length
cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F22; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; B=$HOME/rung3/us_$1/sbs/libGLProgrammability.dylib; O=d_f_r1/f13/ctl3
export FNFUZZ_ALARM_US=30000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv FNFUZZ_ARENA_KB=512
for L in 116 117 118 200 501 502 600 1000; do FNFUZZ_MALLOCLOG=1 FNFUZZ_GRAPHSPEC=d_f_r1/f13/glp_findbind_utab_long$L.txt $FZ $O/ub_one.tsv $S $B 100 2>&1 | grep -a "^MLOG" > $O/mlogL_$L.txt
 echo "== name length $L: per image (after table build)"
 awk '/^MLOGBEGIN/{ph=0; next} /^MLOGSTART/{ph=1; img=$2; st[img]++; next} /^MLOG /{ if(!ph) next; i=$2; if($3=="malloc"){m[i]++; mb[i]+=$5} else if($3=="calloc"){m[i]++; mb[i]+=$5*$7} else if($3=="free" && $5!="0"){f[i]++; fb[i]+=$9} } END{for(i in m) printf "img %s: trials %d  malloc %.2f/trial free %.2f/trial live bytes %d\n", i, st[i], m[i]/st[i], f[i]/st[i], mb[i]-fb[i]}' $O/mlogL_$L.txt
done
echo MLLDONE
