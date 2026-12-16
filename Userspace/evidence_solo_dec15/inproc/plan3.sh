# plan3.sh TAG : per-row trial counts N=min(150,ceil(60/(1-p))) (p = stock-st14 fraction of the row in sc.out; p<=0.1 -> 150; p>=0.5 -> skip) for rows not yet complete; writes ${r}_g<N>.tsv + groups_$r.txt for r in real rot
cd $HOME/rung3/fnf_F/d_inproc/$1 || exit 1
grep -a '^AT\|^DT' sc.out | awk '{n=$2; c[n]++; if (match($0,/stock st=14 /)) k[n]++} END{for(n in c){p=k[n]/c[n]; if (p>=0.5) N=0; else if (p<=0.1) N=150; else {N=int(60/(1-p)); if (N*(1-p)<60) N++; if (N>150) N=150}; print n, c[n], k[n]+0, N}}' > p_sc.txt
grep -a -i 'throw\|terminate\|abort\|unexpected' real.tsv | awk -F'\t' '{print $2}' > skip_pat.txt
for r in real rot; do
  files="$r.out"; for x in ${r}2.out ${r}3.out; do [ -f $x ] && files="$files $x"; done
  cat $files | grep -a '^AT\|^DT' | awk '{n=$2; t=$4; if (!((n,t) in s)) {s[n,t]=1; c[n]++}} END{for(n in c) print n, c[n]}' > cnt3_$r.txt
  rm -f ${r}_g*.tsv groups_$r.txt
  grep -v '^#' $r.tsv | awk -F'\t' -v P=p_sc.txt -v C=cnt3_$r.txt -v SK=skip_pat.txt '
   BEGIN{while((getline l<P)>0){split(l,a," "); N[a[1]]=a[4]} while((getline l<C)>0){split(l,b," "); D[b[1]]=b[2]} while((getline l<SK)>0) S[l]=1}
   {nm=$2; if (nm in S) next; if (!(nm in N)) n=150; else n=N[nm]; if (n==0) next; if ((nm in D) && D[nm]>=n) next; print n "\t" $0}' > ${r}_rem.txt
  for n in `cut -f1 ${r}_rem.txt | sort -n -u`; do
    (grep '^#' $r.tsv; awk -F'\t' -v n=$n '$1==n{sub(/^[0-9]+\t/,""); print}' ${r}_rem.txt) > ${r}_g$n.tsv; echo $n ${r}_g$n.tsv >> groups_$r.txt
  done
  echo "$1 $r: remaining rows `wc -l < ${r}_rem.txt`, groups `wc -l < groups_$r.txt`, trial-sum `cut -f1 ${r}_rem.txt | awk '{s+=\$1} END{print s+0}'`"
done
