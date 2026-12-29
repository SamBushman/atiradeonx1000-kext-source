# psnRaReleaseUse block 0xc5b10 (stock GLDriver md5 5d63b5e3, function 0xc59c0, size 580 + outlined tail to 0xc5c40) is statically unreachable (G, Dec 28 G5 ~22:55)
Stock code (prove_dead_ra_stock.txt):
```
c5af0 cmplw cr7,r10,r7      c5b08 cmplw cr7,r10,r0
c5af4 bge   cr7,0xc5b3c     c5b0c ble   cr7,0xc5b24
c5af8 addi  r0,r7,-1        c5b10 li r0,1 ; mtctr r0 ; b 0xc5b24   <- the block
c5afc subf r2,r10,r7 ; slwi r9,r7,2 ; mtctr r2
```
1. CFG: the only predecessor of 0xc5b10 is the fall-through of `ble` at 0xc5b0c. Whole-text scan: no branch targets 0xc5b10 and none targets (0xc5af0, 0xc5b10] (so r0 = r7-1 at 0xc5af8 is always executed on the way); the only branches from outside the function's 580-byte range into its interior are 0xc5c0c/0xc5c1c/0xc5c38 (the function's own outlined tail) targeting 0xc5ac0/0xc5aa4/0xc5ba0, none inside the region above; no data word points into the function.
2. Guard (unsigned 32-bit): 0xc5af8 is reached only when r10 <u r7 (bge not taken). r0 = r7 - 1 (mod 2^32). The fall-through of `ble` needs r10 >u r0 = r7-1. r10 <u r7 implies r7 >= 1 so no wrap and r10 <=u r7-1. Contradiction for every r7, r10 (independent of how r7/r10 were computed). z3 over all 2^32 x 2^32: unsat (last line of prove_dead_ra_stock.txt).
3. Emulation: psnRaReleaseUse 26/27 blocks hit in 300 trials; the only missing block is 0xc5b10.
4. Head: the rebuilt function (head 20782dd9, 0xd0d7c) keeps the structurally identical block at 0xd0ee4 (`li r0,1; mtctr r0`) behind `ble` at 0xd0ee0 with r9 = r7-1 (prove_dead_ra_head_region.txt): same guard, equally unreachable; stock denominator only needs the stock block.
Exclusion request: blocks_ra1.tsv (26 leaders = true-extent 27 minus 0xc5b10), row note 'N block(s) proven unreachable'. No other rows have proven-unreachable blocks except BitSet__clearAllWords 0x134dd0.
