# usage: gates336.sh NEWSHA
cd $HOME/rung3/fnf_F || exit 1
PATH=/usr/local/opt/ld64/bin:/usr/local/bin:$PATH gcc-7 -O1 -w -o fnfuzz_F21 fnfuzz_F21.c -ldl || exit 1
FZ=$PWD/fnfuzz_F21; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; OLD=$HOME/rung3/us_k325/sbs/libGLProgrammability.dylib; NEW=$HOME/rung3/us_$1/sbs/libGLProgrammability.dylib; O=d_f_r1/f13/g336; P=d_f_r1/f13; mkdir -p $O; cp $S $O/stock_copy.dylib
export FNFUZZ_ALARM_US=30000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv FNFUZZ_ARENA_KB=512
UB=$P/ctl3/ub_one.tsv
flt() { grep -a "^DIFF\|^fnfuzz:\|^RESULT" | sed -e "s/ f1=[0-9a-f]*//" -e "s/ | args.*//" | cut -c1-300; }
echo "== new image: $NEW"; ls -l $NEW | cut -c30-90
for K in old new; do I=$OLD; [ $K = new ] && I=$NEW
  FNFUZZ_RLOG=1 FNFUZZ_UTABCLS=1 FNFUZZ_GRAPHSPEC=$P/glp_findbind_utab_spec.txt $FZ $UB $S $I 600 > $O/utab_$K.full 2>&1
  echo "== utab spec, stock vs $K: "; flt < $O/utab_$K.full
  grep -a "^RLOG img R" $O/utab_$K.full | awk '{print $5, $7}' | sort -u > $O/r3_$K.txt; wc -l < $O/r3_$K.txt
done
echo "== rebuilt-new vs rebuilt-old r3 per trial (600 trials): differing seeds:"; awk 'NR==FNR{o[$1]=$2;next} {if(o[$1]!=$2) n++; t++} END{print n+0, "of", t}' $O/r3_old.txt $O/r3_new.txt
echo "== class split of new vs stock differing trials (seed->trial map from ctl3/seedmap.txt)"
grep -a "^DT" $O/utab_new.full | sed -e 's/.*trial \([0-9]*\) mode.*/\1/' > $O/dt_new.txt
grep -a "^UTABCLS img R" $O/utab_new.full | awk '{print $5, $9}' | sort -u > $O/cls_new.txt
awk 'NR==FNR{t[$1]=$2;next} {print t[$1], $2}' $P/ctl3/seedmap.txt $O/cls_new.txt > $O/tcls_new.txt
awk 'NR==FNR{d[$1]=1;next} {n[$2]++; if(d[$1]) k[$2]++} END{for(c in n) print c, "differ", k[c]+0, "of", n[c]}' $O/dt_new.txt $O/tcls_new.txt
echo "== weak spec no-match, stock vs new, 600"; FNFUZZ_GRAPHSPEC=$P/glp_findbind_spec.txt $FZ $UB $S $NEW 600 2>&1 | flt
echo "== controls on utab with new: stock-copy"; FNFUZZ_GRAPHSPEC=$P/glp_findbind_utab_spec.txt $FZ $UB $S $O/stock_copy.dylib 600 2>&1 | flt
awk -F'\t' -v a=BindingTable__FindClientUniformBindingLocationByName -v b=BindingTable__FindUniformBindingByName '/^#/{print;next} $2==a||$2==b' full/full_glprogk325_imp.tsv > $O/ub2.tsv
awk -F'\t' 'BEGIN{OFS="\t"}{if(/^#anchor/){$4=$3}else if(!/^#/){$4=$3};print}' $O/ub2.tsv > $O/ub2_copy.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{h=h $0 "\n";next} {n++; row[n]=$0; rb[n]=$4} END{printf "%s", h; for(i=1;i<=n;i++){split(row[i],f,"\t"); j=(i==1)?2:1; f[4]=rb[j]; print f[1]"\t"f[2]"\t"f[3]"\t"f[4]"\t"f[5]"\t"f[6]"\t"f[7]}}' $O/ub2.tsv > $O/ub2_mis.tsv
echo "== mismatch (rebuilt addr of the other row):"; FNFUZZ_GRAPHSPEC=$P/glp_findbind_utab_spec.txt $FZ $O/ub2_mis.tsv $S $NEW 600 2>&1 | flt
for L in 116 117 118 200; do for K in old new; do I=$OLD; [ $K = new ] && I=$NEW; echo "== long name $L stock vs $K"; FNFUZZ_RLOG=1 FNFUZZ_GRAPHSPEC=$P/glp_findbind_utab_long$L.txt $FZ $UB $S $I 200 > $O/long${L}_$K.full 2>&1; flt < $O/long${L}_$K.full; grep -a "^RLOG img R" $O/long${L}_$K.full | awk '{print $7}' | sort | uniq -c | tr '\n' ' '; echo; done; done
echo G336DONE
