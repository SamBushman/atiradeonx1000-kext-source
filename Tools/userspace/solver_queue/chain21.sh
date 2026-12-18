# fork H: after nullrun10 (30 lines in out_null10/progress.txt) AND the v5.1 batch (chain20) have ended: F's NULL entry-test set (68 rows after dedupe vs my 10), cov10, ONE parent, own watchdog
cd $HOME/rung3/fnf_F
until [ "$(wc -l < d_solver/out_null10/progress.txt 2>/dev/null | tr -d ' ')" -ge 30 ] 2>/dev/null; do sleep 30; done
sleep 45
while ps -axww -o command | grep -q "[c]hain20.sh"; do sleep 30; done
sh watchdog_h.sh $$ > watchdog_h21.log 2>&1 &
WD=$!
sh nullrun70.sh null_list_f.txt > nullrun70.log 2>&1
kill $WD
