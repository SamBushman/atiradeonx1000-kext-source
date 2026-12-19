#!/bin/bash
# gen355.sh A354 B355 TSV...: writes TSV with head354->head355 (name _head355), rewrites *.data refs to *_h355.data (generated next to the original)
A=$1; B=$2; shift 2
for t in "$@"; do
  d=$(dirname $t); out=$(echo $t | sed 's/head354/head355/')
  python3 $(dirname $0)/remap355.py $A $B $t $out
  for df in $(grep -oE "[A-Za-z0-9_.-]+\.data" $t | sort -u); do
    src=$(ls $d/$df $d/*/$df 2>/dev/null | head -1)
    [ -z "$src" ] && src=$(find $(dirname $d) -maxdepth 2 -name $df | head -1)
    [ -z "$src" ] && { echo "NODATA $df ($t)"; continue; }
    new=${df%.data}_h355.data
    python3 $(dirname $0)/remap355.py $A $B $src $(dirname $src)/$new
    sed -i "s/\b${df//./\\.}\b/$new/g" $out
  done
  echo "$out $(wc -l < $out)"
done
