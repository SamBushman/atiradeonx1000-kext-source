export PATH=/usr/local/bin:/usr/local/opt/ld64/bin:$PATH
cd $HOME/rung3/gleng_pt || exit 1; H=$HOME/rung3/fnf_F/h7; U=$HOME/rung3
I=$U/gleng_ca8c5050/gleng_link/GLEngine_rebuilt
[ "$(md5 -q $I)" = 6a22a35c55f91e4cd1e4fb8a4831b442 ] || { echo wrong-image; exit 1; }
echo "$(date "+%b %d %H:%M:%S") pid=$$ j184 GLEngine 6 Exec rows (ret-v demotions) rerun typed ret i: 00 spec 6938f28ad437 (4 rows), 01 spec 0f9146821ded (2 rows), rot partner 78ae0, gleng_pt_spec_nolc_legs.sh 100 trials, image 6a22a35c (fork H)" >> $U/inflight.txt
export IMG=$I FNFUZZ_ARENA_KB=320
D=$H/led2137
for c in 00:_glColor3fv_ColorMat_Exec,_glColor4f_ColorMat_Exec,_glColor4fv_ColorMat_Exec,_glDrawArrays_Exec 01:_glEvalMesh1_Exec,_glFrustum_Exec; do
  k=${c%%:*}; nm=${c#*:}; echo $nm | tr ',' '\n' > $D/names184_$k.txt
  head -1 $H/led137/gle137_00.tsv > $D/gle184_$k.tsv
  awk -F'\t' 'BEGIN{OFS="\t"} NR==FNR{n[$1]=1;next} ($2 in n){$7="i";print}' $D/names184_$k.txt $D/all.tsv >> $D/gle184_$k.tsv
  cut -f1 $D/gle184_$k.tsv | grep -v '^#' > $D/ids184_$k.txt
  awk -F'\t' 'NR==FNR{i[$1]=1;next} ($1 in i)' $D/ids184_$k.txt $D/ball.tsv > $D/b184_$k.tsv
  echo "j184_$k rows $(grep -vc '^#' $D/gle184_$k.tsv) blocks $(wc -l < $D/b184_$k.tsv)" >> $U/inflight.txt
  python3 $U/fnf_F/retchk.py $D/gle184_$k.tsv GLEngine --fix $D/gle184_${k}_t.tsv || continue
  sh $U/fnf_F/retchk.sh $D/gle184_${k}_t.tsv GLEngine || continue
  sh gleng_pt_spec_nolc_legs.sh h7_f184_$k $I $D/gle184_${k}_t.tsv $D/b184_$k.tsv $H/famA4f/fam_gleng_exec_$k.spec 78ae0 100 > h7_f184_$k.log 2>&1
done
echo "$(date "+%b %d %H:%M:%S") j184 done" >> $U/inflight.txt
