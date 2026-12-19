cd $HOME/rung3/fnf_F || exit 1
L=d_inproc/ip_glprogd230_rz/real.tsv
# alias map: every ledger name >= 96 chars -> LNnnn (stable by first appearance)
awk -F'\t' '!/^#/ && length($2)>=96 && !s[$2]++ {printf "%s\tLN%03d\n",$2,++n}' $L > d_solver/alias.map
cat d_solver/alias.map | awk -F'\t' '{print length($1), $2}'
awk -F'\t' 'BEGIN{OFS="\t"} NR==FNR{m[$1]=$2;next} /^#/{print;next} {if($2 in m)$2=m[$2]; print}' d_solver/alias.map $L > d_inproc/alias_rz.tsv
grep -c . $L d_inproc/alias_rz.tsv
sed 's#^L=d_inproc/ip_glprogd230_\$T/real.tsv#L=d_inproc/alias_$T.tsv#' solver_run_d230s.sh > solver_run_d230a.sh
grep -n '^L=' solver_run_d230a.sh
# alias specs + cmds rows for the 12 rows
: > cmds_long.tsv
while IFS='	' read row addr typ nm cmd cls; do
  case "$row" in ????????????????????????????????????????????????????????????????????????????????????????????????*) ;; *) continue;; esac
  al=$(awk -F'\t' -v r="$row" '$1==r{print $2}' d_solver/alias.map)
  [ -n "$al" ] || { echo "NO ALIAS for $row"; continue; }
  sed "s#^func $row\$#func $al#; s#$row#$al#g" d_solver/specs_v8/${row}_$addr.spec > d_solver/specs_v8/${al}_$addr.spec
  c=$(echo "$cmd" | sed "s#$row#$al#g; s#sh [^ ]*solver_run.sh#sh $HOME/rung3/fnf_F/solver_run_d230a.sh#")
  printf '%s\t%s\t%s\t%s\t%s\t%s\n' "$al" "$addr" "$typ" "$al" "$c" "$cls" >> cmds_long.tsv
done < cmds_v9.tsv
wc -l cmds_long.tsv; cut -c1-260 cmds_long.tsv | head -3
grep -h '^func' d_solver/specs_v8/LN*_*.spec | sort | uniq -c
