#!/bin/sh
# usage: sh run_va.sh IMAGE ATEXIT_OFF CXA_OFF MODE OUT   (G5, nice; vatest built gcc -arch ppc -g)
nice gdb -batch -x ${GDB:-va_cov.gdb} --args ./vatest "$1" AVACreateRenderer "$2" "$3" "$4" > "$5" 2>&1
