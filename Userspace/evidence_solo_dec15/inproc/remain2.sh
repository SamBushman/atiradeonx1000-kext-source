# remain2.sh TAG : after killing real2/rot2: real3.tsv/rot3.tsv = rows not complete in real.out+real2.out (rot likewise) and not skipped (sc st14 >=50% of trials, or throw/abort/unexpected names)
cd $HOME/rung3/fnf_F/d_inproc/$1 || exit 1
for r in real rot; do cat $r.out `[ -f ${r}2.out ] && echo ${r}2.out` | grep -a '^AT\|^DT' | awk '{n=$2; c[n]++} END{for(n in c) print n, c[n]}' > cnt2_$r.txt; done
grep -a '^AT\|^DT' sc.out | awk '{n=$2; c[n]++; if (match($0,/stock st=14 /)) k[n]++} END{for(n in c) if (k[n]*2>=c[n]) print n}' > skip_sc50.txt
grep -a -i 'throw\|terminate\|abort\|unexpected' real.tsv | awk -F'\t' '{print $2}' > skip_pat.txt
cat skip_sc50.txt skip_pat.txt | sort -u > skip2.txt
for r in real rot; do
  awk '$2>=150{print $1}' cnt2_$r.txt > done2_$r.txt
  (grep '^#' $r.tsv; grep -v '^#' $r.tsv | awk -F'\t' 'NR==FNR{s[$1]=1;next} !($2 in s)' skip2.txt - | awk -F'\t' 'NR==FNR{d[$1]=1;next} !($2 in d)' done2_$r.txt -) > ${r}3.tsv
  echo "$1 $r: done `wc -l < done2_$r.txt` skip `wc -l < skip2.txt` remaining `grep -vc '^#' ${r}3.tsv` of `grep -vc '^#' $r.tsv`"
done
