# fork H: F's first f_request batch (_InitCPP rz/ctx x2 specs, samplerErrorCheck ctx/imp) on head354, after chain37/38/39 end. Own parent chain.
cd $HOME/rung3/fnf_F
while ps auxww | grep -E "[c]hain37.sh|[c]hain38.sh|[c]hain39.sh" > /dev/null; do sleep 60; done
echo "chain40 start $(date +%H:%M:%S)" >> d_solver/chain40.log
sh run_all_cu.sh cmds_fr.tsv 5 100 > run_all_fr.log 2>&1
echo "chain40 end $(date +%H:%M:%S)" >> d_solver/chain40.log
