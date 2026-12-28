set confirm off
set height 0
set width 0
set breakpoint pending on
unset environment LINES
unset environment COLUMNS
break *0x28d802c
run
echo ==ENTRY==\n
info registers
x/256wx $sp-0x400

x/48wx 0x50005e30
x/48wx 0x50013498
x/48wx 0x5000ce10
x/48wx 0x50012f08
x/48wx 0x5000ac74
continue
echo ==STOP1==\n
info registers
x/16i $pc-32
x/300wx $sp-0x100

x/48wx 0x50005e30
x/48wx 0x50013498
x/48wx 0x5000ce10
x/48wx 0x50012f08
x/48wx 0x5000ac74
