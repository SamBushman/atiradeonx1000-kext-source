# usage: final336.sh SHA   - every #336 gate on the image ~/rung3/us_SHA/sbs/libGLProgrammability.dylib; logs d_f_r1/f13/final_SHA/*.log; run on the G5 from ~/rung3/fnf_F
SHA=$1; cd $HOME/rung3/fnf_F || exit 1; L=d_f_r1/f13/final_$SHA; mkdir -p $L
sh e4k/gates336_v6.sh $SHA > $L/g336.log 2>&1              # utab (old FAIL / new PASS), no-match, mismatch, long names 116..1000 (116..502 here; 600/1000 in long2)
sh e4k/ctl336.sh $SHA > $L/g336_controls.log 2>&1          # stock-copy control (PASS) + mismatch control (FAIL)
sh e4k/long2_v6.sh $SHA > $L/long2.log 2>&1                # 600 / 1000-byte names + MALLOCLOG for them
sh e4k/mlogLong.sh $SHA > $L/mlogLong.log 2>&1             # MALLOCLOG per length 116..502
sed "s/us_0b49b253/us_$SHA/" e4k/mlog336_v5.sh > e4k/mlog336_$SHA.sh; sh e4k/mlog336_$SHA.sh > $L/mlog.log 2>&1   # MALLOCLOG zzz/mvp/br/gl_x
uptime > $L/load.txt; SHA=$SHA sh e4k/bench336_v5.sh > $L/bench4.log 2>&1; SHA=$SHA sh e4k/bench128_v5.sh > $L/bench128.log 2>&1; uptime >> $L/load.txt
echo FINAL336DONE > $L/done
