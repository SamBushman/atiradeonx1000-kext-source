# H verification of G's proven-unreachable block 0xd2604, _gleImagingTexFormatToInternal (Dec 28)
Stock GLEngine md5 02f4a2854a95be1f2853baeb99ae22b3 (the image the GLEngine runs use).
1. Re-ran G's prove_dead_gle_imaging.py on the stock image: byte-identical to G's prove_dead_gle_imaging_stock.txt (md5 fe50607ea9ec5063a16d1de11558076d), z3 unsat.
2. Own capstone whole-text scan (H_verify_dead_block_gle.py md5 d20660e4b68571e955df3126a0222181, output md5 56dc5bade08d73077e866b566f74299e): only branch into [0xd25ac,0xd2604] is bgt@0xd25d4 -> 0xd25e4; no aligned image word points into it; no bctr in 0xd24f4..0xd2724. Hand derivation of the guard chain (0xd2590..0xd2604): r3 is never written (only r0 built by li/ori); reaching 0xd2604 needs r3 <=u 0x8817, !=0x84ed, <=u 0x84ed, !=0x84ea, >u 0x84ea, !=0x84eb, !=0x84ec: empty.
3. Condition 3 of the ruling is dead-in-STOCK: satisfied. (G's head analysis not required for the count.)
