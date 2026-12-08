#!/bin/sh
# pcdshark_gui.command - runs pcdshark2.sh captures inside the Aqua session (Shark needs the console bootstrap). Run: ssh G5 'open -a Terminal ~/rung3/pcd_dec07/pcdshark_gui.command'
cd $HOME/rung3/pcd_dec07
D=$HOME/rung3/pcd_dec07/shark2
rm -rf $D; mkdir -p $D
sh pcdshark2.sh light_S none "lighting move light" $D
sh pcdshark2.sh light_R 2593a8cd "lighting move light" $D
sh pcdshark2.sh mat_S none "matrix change + draw" $D
sh pcdshark2.sh mat_R 2593a8cd "matrix change + draw" $D
touch $D/ALL
