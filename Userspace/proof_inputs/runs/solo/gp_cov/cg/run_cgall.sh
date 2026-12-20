#!/bin/sh
cd $HOME/rung3/proof_h/gp
while [ ! -f dd_d11/out/all.done ]; do sleep 20; done
sh dd_run.sh cov1 led_d08i_d2.tsv d89b_blocks.tsv; sh dd_run.sh cov2 led_d06r_d2.tsv d614_blocks.tsv
