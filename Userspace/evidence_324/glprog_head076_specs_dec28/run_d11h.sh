#!/bin/sh
# fork G: yyparse D11/D12 directed run on head 076704cf (tag d11h); needs data_g2_h076.tsv led_d11r_h076.tsv maskheap_h076.txt in this dir
export PATH=/usr/local/bin:$PATH; ulimit -u 280
cd $HOME/rung3/g181_g1 || exit 1
cp -n cases_d11.txt cases_d11h.txt
export DATA=data_g2_h076.tsv GB=$HOME/rung3/us_f7e3be71/glprog/libGLProgrammability.dylib MH=$(cat maskheap_h076.txt)
echo "$(date '+%b %d %H:%M:%S') pid=$$ G d11h yyparse directed run on 076704cf start" >> $HOME/rung3/inflight.txt
python3 dr_drive.py d11h spec_d11_tpl.txt led_d11r_h076.tsv $GB yyparse 1 ec70 > d11h_summary.txt 2>&1
echo "$(date '+%b %d %H:%M:%S') pid=$$ G d11h done" >> $HOME/rung3/inflight.txt
touch d11h.done
