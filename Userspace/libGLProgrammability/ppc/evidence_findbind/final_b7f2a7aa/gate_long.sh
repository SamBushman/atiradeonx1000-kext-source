# usage: gate_long.sh SHA - #338 v4 long-name/collision gate: returned r3 per seed (RLOG), new image vs old k325 rebuilt vs 119bd566 rebuilt, 600 trials per spec; run on G5 from ~/rung3/fnf_F
SHA=$1; cd $HOME/rung3/fnf_F || exit 1; L=d_f_r1/f13/final_$SHA; O=d_f_r1/f13/g338; I=$HOME/rung3/us_$SHA/sbs/libGLProgrammability.dylib; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; FZ=$PWD/fnfuzz_F23
OLD=$HOME/rung3/us_k325/sbs/libGLProgrammability.dylib; MID=$HOME/rung3/us_119bd566/sbs/libGLProgrammability.dylib
export FNFUZZ_ALARM_US=30000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv FNFUZZ_ARENA_KB=512 FNFUZZ_RLOG=1
mkled() { FA=$(nm $1 | grep -a " __ZN12BindingTable31FindAttribBindingLocationByNameEPKc$" | awk '{print $1}' | sed 's/^0*//'); AN=$(nm $1 | grep -a " _AddAtom$" | awk '{print $1}' | sed 's/^0*//'); T=$(printf '\t'); printf "#anchor${T}_AddAtom${T}97b85cd8${T}$AN\n181${T}BindingTable__FindAttribBindingLocationByName${T}97bb0f58${T}$FA${T}228${T}pp${T}v\n" > $2; }
mkled $I $L/led_new_long.tsv; mkled $OLD $L/led_old_long.tsv; mkled $MID $L/led_mid_long.tsv
FC=$(nm $I | grep -a " __ZN12BindingTable38FindClientUniformBindingLocationByNameEPKc$" | awk '{print $1}' | sed 's/^0*//'); T=$(printf '\t'); sed "s/^\\(181${T}BindingTable__FindAttribBindingLocationByName${T}97bb0f58${T}\\)[0-9a-f]*/\\1$FC/" $L/led_new_long.tsv > $L/led_mis_long.tsv
: > $L/long338.log
for n in long_L130 long_L100; do FNFUZZ_RLOG=0 FNFUZZ_MALLOCLOG=1 FNFUZZ_GRAPHSPEC=d_f_r1/f13/$n.txt $FZ $L/led_new_long.tsv $S $I 20 2>&1 | grep -a "^MLOG R malloc" | awk -v n=$n '{print n, "R malloc size", $5}' | sort | uniq -c | sort -rn | head -4 >> $L/long338.log; done
for f in d_f_r1/f13/long_*.txt; do n=`basename $f .txt`
  FNFUZZ_GRAPHSPEC=$f $FZ $L/led_old_long.tsv $S $OLD 600 2>&1 | grep -a "^RLOG img R" | awk '{print $5, $7}' | sort -u > $L/ll_old.txt
  FNFUZZ_GRAPHSPEC=$f $FZ $L/led_mid_long.tsv $S $MID 600 2>&1 | grep -a "^RLOG img R" | awk '{print $5, $7}' | sort -u > $L/ll_mid.txt
  FNFUZZ_GRAPHSPEC=$f $FZ $L/led_new_long.tsv $S $I 600 2>&1 | grep -a "^RLOG img R" | awk '{print $5, $7}' | sort -u > $L/ll_new.txt
  FNFUZZ_GRAPHSPEC=$f $FZ $L/led_new_long.tsv $S $I 600 2>&1 | grep -a "^RLOG img S" | awk '{print $5, $7}' | sort -u > $L/ll_stock.txt
  echo "$n: new vs old k325 differing seeds: $(awk 'NR==FNR{o[$1]=$2;next} {t++; if(o[$1]!=$2) d++} END{print d+0, "of", t}' $L/ll_old.txt $L/ll_new.txt); new vs 119bd566: $(awk 'NR==FNR{o[$1]=$2;next} {t++; if(o[$1]!=$2) d++} END{print d+0, "of", t}' $L/ll_mid.txt $L/ll_new.txt); new returns hit(!=ffffffff) in $(awk '$2!="ffffffff"{c++} END{print c+0}' $L/ll_new.txt) seeds, stock in $(awk '$2!="ffffffff"{c++} END{print c+0}' $L/ll_stock.txt)" >> $L/long338.log
done
for n in long_L130 long_L101 long_L100; do FNFUZZ_GRAPHSPEC=d_f_r1/f13/$n.txt $FZ $L/led_mis_long.tsv $S $I 200 2>&1 | grep -a "^RESULT\|^DIFF" | cut -c1-140 | sed "s/^/mismatch control $n: /" >> $L/long338.log; done
echo LONGDONE >> $L/long338.log
