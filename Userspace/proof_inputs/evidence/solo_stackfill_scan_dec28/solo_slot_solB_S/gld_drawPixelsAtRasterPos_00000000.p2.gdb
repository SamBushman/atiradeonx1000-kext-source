set confirm off
set height 0
set width 0
set breakpoint pending on
unset environment LINES
unset environment COLUMNS
break *0x28218b0
run
set $n = 0
while $n < 30000
  stepi
  printf "T %x %x\n", $pc, $r1
  set $n = $n + 1
end
