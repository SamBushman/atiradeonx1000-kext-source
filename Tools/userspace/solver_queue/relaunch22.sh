cd $HOME/rung3/fnf_F
awk -F'\t' 'length($1)>=96{print $1"\t"$2}' cmds_v9.tsv > d_solver/out13/longname_rows.txt
wc -l < d_solver/out13/longname_rows.txt
awk -F'\t' 'length($1)<96' cmds_v9.tsv > cmds_v9s.tsv
wc -l < cmds_v9s.tsv
n=0
while IFS='	' read r a rest; do [ -f d_solver/out13/$r.$a.done ] || n=$((n+1)); done < cmds_v9s.tsv
echo remaining $n
mv d_solver/INVALID d_solver/INVALID.chain20_longname_1648
sed 's/cmds_v9.tsv/cmds_v9s.tsv/; s/watchdog_h20.log/watchdog_h22.log/' chain20.sh > chain22.sh
tail -3 chain22.sh
ps -axww -o pid,command | grep -E 'fnfuzz_stubfn_cov8|run_all13' | grep -v grep | wc -l
