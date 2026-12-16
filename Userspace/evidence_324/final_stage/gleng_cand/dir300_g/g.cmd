set confirm off
handle SIGALRM nostop noprint pass
run
info registers r1 r3 r4 r5 r6 r7 r8 r9 r10 pc lr
x/2i $pc
info mach-regions
x/bx $r3+0x1868
x/wx $r3+0x1864
quit
