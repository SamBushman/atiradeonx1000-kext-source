# H verification of G's proven-unreachable block 0xc5b10, psnRaReleaseUse (Dec 28, G5 22:41 PST)
Stock GLDriver md5 5d63b5e3d86e770daa6aee657bc784c2 (local copy identical).
1. Re-ran G's prove_dead_ra.py on the stock image: output byte-identical to G's prove_dead_ra_stock.txt (md5 a4fd3c4a2f2c94b2f54d0453b4062223), z3 unsat.
2. Own capstone whole-text scan (H_verify_dead_block_ra.py md5 4f4e3ec2a5fb4286270431832dc630c4, output md5 ad965467761d16f0069ca67e437082c0): no b/bc targets (0xc5af0,0xc5b10]; no aligned image word points into that range; no bctr in 0xc59c0..0xc5c44. The only entry to 0xc5b10 is ble@0xc5b0c fall-through. Guard arithmetic re-derived by hand (see script last line): contradiction for all 32-bit r7, r10; r10/r7 are not written between 0xc5af0 and 0xc5b08.
3. Head equivalent block 0xd0ee4 only per G's region dump (md5 76af3475...); condition (3) concerns stock.
Limit: relative-offset jump tables could not be excluded by the data-word scan, but there is no bctr in the function so none can reach it.
