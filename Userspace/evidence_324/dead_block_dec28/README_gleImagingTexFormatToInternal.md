# GLEngine _gleImagingTexFormatToInternal block 0xd2604 (stock function 0xd24f4, size 560) is statically unreachable (G, Dec 28 G5 ~23:20)
Image: emu/j137/GLEngine_stockcopy (md5 02f4a2854a95be1f2853baeb99ae22b3; byte copy of the stock GLEngine used by the GLEngine runs; H to confirm against the stock md5). Evidence: prove_dead_gle_imaging_stock.txt (disassembly 0xd25b8..0xd2610, whole-text branch scan, z3).
```
d25ac ori r0,r0,0x84ed ; d25b0 cmpw r3,r0 ; d25b4 beq 0xd26f0         (r3 != 0x84ed)
d25b8 cmplwi r3,0x84ed ; d25bc bgt 0xd2608                          (r3 <=u 0x84ed)
d25c4 ori r0,r0,0x84ea ; d25c8 cmpw ; d25cc beq 0xd2700             (r3 != 0x84ea)
d25d0 cmplwi r3,0x84ea ; d25d4 bgt 0xd25e4                          (only way into 0xd25e4: r3 >u 0x84ea)
d25e4..d25f0  cmpw r3,0x84eb ; beq 0xd26f8                          (r3 != 0x84eb to fall on)
d25f4..d2600  cmpw r3,0x84ec ; beq 0xd2710                          (r3 != 0x84ec to fall on)
d2604 b 0xd271c                                                      <- the block
```
r3 is not modified on this path (only r0 is built with li/ori). Reaching 0xd2604 needs r3 >u 0x84ea, r3 <=u 0x84ed, r3 != 0x84ed, r3 != 0x84eb, r3 != 0x84ec: empty. z3 over all 2^32 values: unsat. The whole-text scan finds exactly one branch into [0xd25e4,0xd2604] (bgt at 0xd25d4 -> 0xd25e4) and no data word into the region. Emulator search (30000 tuples) reaches 57/58 leaders; only 0xd2604 is never hit. Dead in STOCK (this is the stock block; condition 3). Row note request: '1 block proven unreachable'; blocks file for the row excludes 0xd2604.

## Head counterpart (G, G5 Dec 28 23:13)
Stock block 0xd2604 is a lone `b 0xd271c` after the 0x84eb/0x84ec compares. Head 6a22a35c (function 0xeda10) is compiled differently: `bne cr7,0xedb90` at 0xedb4c (after cmpw r3,0x84ec) goes straight to the default arm 0xedb90, so there is no separate empty-fallthrough block; the 0x84ec arm (edb50, ret 0x8049) is a real block that the 57 covered stock leaders map to. Head therefore has no counterpart to the dead block and nothing is left uncovered by excluding it. (Manual disassembly of edaf0..edb90, not a z3 proof of head.)
