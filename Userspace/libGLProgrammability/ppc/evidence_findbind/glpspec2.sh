cd $HOME/rung3/fnf_F || exit 1
FZ=$PWD/fnfuzz_F17; S=/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib; B=$HOME/rung3/us_k325/sbs/libGLProgrammability.dylib; L=full/full_glprogk325_imp.tsv; O=d_f_r1/f13/ctl3; mkdir -p $O; cp $S $O/stock_copy.dylib
export FNFUZZ_ALARM_US=30000000 FNFUZZ_STACKFILL=0 FNFUZZ_STACKFILL2=5a5a5a5a FNFUZZ_RUNINIT=1 FNFUZZ_NANCANON=1 FNFUZZ_FLOATARGS=1 FNFUZZ_LISTUNINF=1 FNFUZZ_LAZYSTOCK2=1 FNFUZZ_LISTDIFFS=1 FNFUZZ_INTERPOSE=1 FNFUZZ_IMPORT_NARGS=$PWD/nargs_glprog.tsv FNFUZZ_ARENA_KB=512
row() { awk -F'\t' -v a="$1" -v b="$2" '/^#/{print;next} $2==a||$2==b' $L; }
flt() { grep -a "^DIFF\|^fnfuzz:\|^RESULT" | sed -e "s/ f1=[0-9a-f]*//" -e "s/ | args.*//" | cut -c1-300; }
row BindingTable__FindClientUniformBindingLocationByName BindingTable__FindUniformBindingByName > $O/ub_real.tsv
awk -F'\t' 'BEGIN{OFS="\t"}{if(/^#anchor/){$4=$3}else if(!/^#/){$4=$3};print}' $O/ub_real.tsv > $O/ub_copy.tsv
awk -F'\t' 'BEGIN{OFS="\t"} /^#/{h=h $0 "\n";next} {n++; row[n]=$0; rb[n]=$4} END{printf "%s", h; for(i=1;i<=n;i++){split(row[i],f,"\t"); j=(i==1)?2:1; f[4]=rb[j]; print f[1]"\t"f[2]"\t"f[3]"\t"f[4]"\t"f[5]"\t"f[6]"\t"f[7]}}' $O/ub_real.tsv > $O/ub_mismatch.tsv
row _glpDisassemble1Op _glpDisassemble1Op > $O/d1_real.tsv
echo "== (weaker) glp_findbind_spec.txt = NO-MATCH PATH ONLY (hand-built table)"; FNFUZZ_GRAPHSPEC=d_f_r1/f13/glp_findbind_spec.txt $FZ $O/ub_real.tsv $S $B 600 2>&1 | flt
echo "== _glpDisassemble1Op glp_d1op_spec.txt opcode word0>>18&0xff = 0..0x70 (113 entries)"; FNFUZZ_GRAPHSPEC=d_f_r1/f13/glp_d1op_spec.txt $FZ $O/d1_real.tsv $S $B 600 2>&1 | flt
for K in real copy mismatch; do B2=$B; [ $K = copy ] && B2=$O/stock_copy.dylib
  echo "== utab (stock-built BindingTable) $K"; FNFUZZ_UTABCLS=1 FNFUZZ_GRAPHSPEC=d_f_r1/f13/glp_findbind_utab_spec.txt $FZ $O/ub_$K.tsv $S $B2 600 > $O/utab_$K.full 2>&1; flt < $O/utab_$K.full
  echo "classes (rebuilt runs, one per trial):"; grep -a "^UTABCLS img R" $O/utab_$K.full | awk '{c[$6]++} END{for(k in c)print "  "k, c[k]}'; done
echo SPEC2DONE
