# usage: long2_v6.sh SHA - names of 600 and 1000 chars (istr specs; the 512-field limit of a type rules out u8 specs), stock vs old / new, 200 trials, and MALLOCLOG per length
cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F22; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; OLD=$HOME/rung3/us_k325/sbs/libGLProgrammability.dylib; NEW=$HOME/rung3/us_$1/sbs/libGLProgrammability.dylib; P=d_f_r1/f13; O=$P/ctl3; UB=$O/ub_one.tsv
export FNFUZZ_ALARM_US=30000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv FNFUZZ_ARENA_KB=512
flt() { grep -a "^SPEC \|^DIFF\|^fnfuzz:\|^RESULT" | sed -e "s/ f1=[0-9a-f]*//" -e "s/ | args.*//" | cut -c1-300; }
for L in 600 1000; do for K in old new; do I=$OLD; UBI=$P/ctl3/ub_one_k325.tsv; [ $K = new ] && { I=$NEW; UBI=$UB; }; echo "== long name $L stock vs $K"; FNFUZZ_GRAPHSPEC=$P/glp_findbind_utab_long$L.txt $FZ $UBI $S $I 200 2>&1 | flt; done; done
unset FNFUZZ_LISTDIFFS
for L in 600 1000; do FNFUZZ_MALLOCLOG=1 FNFUZZ_GRAPHSPEC=$P/glp_findbind_utab_long$L.txt $FZ $UB $S $NEW 100 2>&1 | grep -a "^MLOG" > $O/mlogL_$L.txt
 echo "== name length $L: per image (after table build)"
 awk '/^MLOGBEGIN/{ph=0; next} /^MLOGSTART/{ph=1; img=$2; st[img]++; next} /^MLOG /{ if(!ph) next; i=$2; if($3=="malloc"){m[i]++; mb[i]+=$5} else if($3=="calloc"){m[i]++; mb[i]+=$5*$7} else if($3=="free" && $5!="0"){f[i]++; fb[i]+=$9} } END{for(i in m) printf "img %s: trials %d  malloc %.2f/trial free %.2f/trial live bytes %d\n", i, st[i], m[i]/st[i], f[i]/st[i], mb[i]-fb[i]}' $O/mlogL_$L.txt
done
echo LONG2DONE
