#!/bin/sh
# retchk.sh LEDGER CORPUS : ret-type preflight + structural ledger-vs-image address check.
# Image checked = $IMG if set (the image the run executes), else the corpus head image.
PATH=/usr/local/bin:$PATH; F=$HOME/rung3/fnf_F; U=$HOME/rung3
python3 $F/retchk.py "$@" || exit 1
LED=$1; C=$2
if [ -z "$IMG" ]; then case $C in
 GLEngine) IMG=$U/gleng_b12a5097/gleng_link/GLEngine_rebuilt;;
 GLDriver) IMG=$U/gld_r383d/gld_link/ATIRadeonX1000GLDriver_renamed;;
 libGLProgrammability) IMG=$U/us_97d5170e/sbs/libGLProgrammability.dylib;;
 VA) IMG=$U/us_f7ee837fall/va/ATIRadeonX1000VADriver;;
 GA) IMG=$U/us_f7ee837fall/ga/ATIRadeonX1000GA;;
 *) echo "ADDRCHK: no head image for corpus $C (set IMG)"; exit 1;; esac; fi
M=$(md5 -q $IMG) || exit 1
T=$F/nm/run_$M.tsv
if [ ! -s $T ]; then nm -n $IMG 2>/dev/null | awk 'NF==3 && ($2=="t"||$2=="T"){a=$1; sub(/^0+/,"",a); print $3"\t"a}' > $T; echo $M > $F/nm/run_$M.md5; fi
python3 $F/addrchk.py $LED $M $T
