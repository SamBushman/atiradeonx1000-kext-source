#!/bin/sh
# usage: sh run_stock.sh IMAGE INIT_OFF MODE OUTFILE   (G5, nice; dlprobe built gcc -arch ppc -g)
IMG=$1; INIT=$2; MODE=$3; OUT=$4
nice gdb -batch -x stock.gdb --args ./dlprobe $IMG gldCreateContext $INIT $MODE > $OUT 2>&1
