set confirm off
set height 0
handle SIGALRM nostop noprint pass
run /Users/bushmas/rung3/gleng_rerun_11fe9981_imp3/imp3_same_clr.tsv /Users/bushmas/rung3/gleng_fz/GLEngine_stockcopy /Users/bushmas/rung3/gleng_rerun_11fe9981_imp3/stockcopy 100 gleClearPipelineProgram
echo ===SIG===\n
info registers
echo ===BT===\n
bt 10
x/12wx $sp
info sharedlibrary
