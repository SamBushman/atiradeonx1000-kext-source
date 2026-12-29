# BitSet__clearAllWords: block 0x134dd0 of the STOCK function is statically unreachable (G, Dec 28 21:50 G5 date)
Stock GLDriver (md5 5d63b5e3d86e770daa6aee657bc784c2, emu/gld/stock_gld, vmaddr as in the .dis), function 0x134db0..0x134de8 (56 bytes). Head GLDriver 20782dd9 (emu/gld/h7_gld): function 0x1475a0..0x1475d0.
## Stock code (prove_dead_stock.txt lists it)
```
134db0 lwz r3,0(r3)        134dc8 li r0,0
134db4 lwz r0,0(r3)        134dcc bge cr7,0x134dd8
134db8 cmpwi cr7,r0,0      134dd0 li r2,1          <- the block (leader of H's true-extent list)
134dbc beqlr cr7           134dd4 mtctr r2
134dc0 cmplwi cr7,r0,1     134dd8 stw r0,8(r3) ; addi r3,r3,4 ; bdnz 0x134dd8 ; blr
134dc4 mtctr r0
```
## Proof (CFG + guard arithmetic)
1. CFG: 0x134dd0 has exactly one predecessor, the fall-through of `bge cr7,0x134dd8` at 0x134dcc (the previous instruction is a conditional branch, not an unconditional one). Whole-image scan (prove_dead.py, 420185 text words, all b/bc/bdnz forms): the only branches into (0x134db0, 0x134de8) are `bge`@0x134dcc and `bdnz`@0x134de0, both to 0x134dd8; no data word anywhere points into the function's interior (jump tables / function pointers: none). The only entry is 0x134db0.
2. Guard: r0 = *(*r3) at 0x134db4. `cmpwi cr7,r0,0` / `beqlr cr7` returns when r0 == 0, so every path reaching 0x134dc0 has r0 != 0 (beqlr does not modify r0 or cr; nothing between 0x134dbc and 0x134dc0). `cmplwi cr7,r0,1` compares UNSIGNED: LT = (r0 <u 1) = (r0 == 0), which is false for r0 != 0. `mtctr r0`, `li r0,0` modify neither cr7 nor anything the branch reads (the branch reads cr7 only). `bge cr7` = branch if LT == 0: taken for every r0 != 0. So 0x134dd0 executes only if r0 != 0 and r0 <u 1: impossible. z3 over the whole 2^32 domain: `unsat` (prove_dead_stock.txt last line).
3. Emulation (not part of the proof, consistency only): 2012 values of r0 (boundary 0,1,2,3,4,0x7fffffff,0x80000000,0x80000001,0xfffffffe,0xffffffff,0x100,0xffff + 2000 random): the block is visited in 0 runs; 3 distinct visited sets (r0==0 return; r0 >= 1 loop). The 300-trial emulator verdict gl_all3/gl_sub: blocks 4/5, missing exactly 0x134dd0.
## Same in the REBUILT function (nothing hidden)
Head 20782dd9 function 0x1475a0 (head dis in prove_dead_head.txt): `lwz r3,0(r3); lwz r0,0(r3); cmpwi cr7,r0,0; beqlr; mtctr r0; li r0,0; nop; nop; 0x1475c0: stw r0,8(r3); addi r3,r3,4; bdnz 0x1475c0; blr`. The head compiler dropped the dead `cmplwi/bge/li r2,1/mtctr r2`; it has no counterpart of 0x134dd0 and, for r0 != 0, runs the same loop (r0 iterations, CTR = r0; stock: CTR = r0 for r0 >= 1 since bge is always taken) and returns r3 = ctx pointer + 4*r0... identical stores `stw 0,8(r3)` at ascending +4 steps (hits 2012-value comparison: not run; the proof is on reachability only).
## Request/rule application
Condition (1) static proof: this dir. (3) dead in stock: yes (the block exists only in stock; head has none). Rows with other proven-unreachable blocks: NONE established. The other GLDriver loop rows with unreached leaders (README_rw.md list) are unproven gaps (emulator/solver have not reached them), not dead: they must be reached or separately proved with this same procedure (CFG predecessor set + guard arithmetic + z3).
## Files / md5s: see MD5SUMS. prove_dead.py takes IMG (default stock) and the fixed addresses of this function.
