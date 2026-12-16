# remain.sh TAG : after killing real/rot: ledgers real2.tsv/rot2.tsv = rows not complete (150 trials) and not always-st14 in sc / throw-abort stubs
cd $HOME/rung3/fnf_F/d_inproc/$1 || exit 1
for r in real sc rot; do grep -a '^AT\|^DT' $r.out | awk '{n=$2; c[n]++; if (match($0,/stock st=14 /)) k[n]++} END{for(n in c) print n, c[n], k[n]+0}' > cnt_$r.txt; done
awk '$2>=150 && $3>=150{print $1}' cnt_sc.txt > skip_sc14.txt
grep -a -i 'throw\|terminate\|abort\|unexpected' real.tsv | awk -F'\t' '{print $2}' > skip_pat.txt
cat skip_sc14.txt skip_pat.txt | sort -u > skip.txt
awk '$2>=150{print $1}' cnt_real.txt > done_real.txt; awk '$2>=150{print $1}' cnt_rot.txt > done_rot.txt
for r in real rot; do
  (grep '^#' $r.tsv; grep -v '^#' $r.tsv | awk -F'\t' 'NR==FNR{s[$1]=1;next} !($2 in s)' skip.txt - | awk -F'\t' 'NR==FNR{d[$1]=1;next} !($2 in d)' done_$r.txt -) > ${r}2.tsv
  echo "$1 $r: done `wc -l < done_$r.txt` skip `wc -l < skip.txt` remaining `grep -vc '^#' ${r}2.tsv` of `grep -vc '^#' $r.tsv`"
done
