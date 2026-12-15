set confirm off
break *0x1d879fc
run
printf "AFTER-CALL r1=%x slot=%x r3=%x\n", $r1, *(int*)($r1+0x48), $r3
x/4wx $r1+0x48
quit
