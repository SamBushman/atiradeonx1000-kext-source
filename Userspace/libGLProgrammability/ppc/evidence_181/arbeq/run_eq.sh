#!/bin/sh
# run_eq.sh: arbeq over every differing (corpus,shader) row of per_shader_attribution.tsv
cd ~/g5logs/g181/symq
awk -F'\t' 'NR>1{print $1"\t"$2}' ../attrib/table.tsv | while IFS="	" read d n; do
  s=$d/stock_$n.txt; r=$d/rebuilt_$n.txt; [ -f "$s" ] || { echo "$d	$n	MISSING"; continue; }
  echo "$d	$n	$(python3 arbeq.py $s $r | head -1)"; done
