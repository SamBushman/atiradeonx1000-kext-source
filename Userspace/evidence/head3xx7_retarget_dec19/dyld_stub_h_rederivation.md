# GLDriver dyld_stub_binding_helper: H independent re-derivation of G 24f342b8 (Dec 20)
Images (md5 checked): head3xx6 1d30c6ac1285b5eb519e320d51bb53b2 stub at 0xd00; head3xx7 20782dd9f79c8d4312cc3d0e5a267a35 stub at 0xc80 (raw big-endian words read straight from the files, my own parser, not G's tool).
words (old / new):
 0 7c0802a6 mflr r0 | same
 1 429f0005 bcl 20,31,+4 | same
 2 7d8802a6 mflr r12 (r12 = stub+8) | same
 3 7c0803a6 mtlr r0 | same
 4 7d806378 mr r0,r12 | same
 5 3d8c001e addis r12,r12,0x1e | same
 6 818c82f8 / 818c8378 lwz r12,-0x7d08 / -0x7c88 (r12) : EA = (0xd08 | 0xc88) + 0x1e0000 + disp = 0x1d9000 in BOTH
 7 7d8903a6 mtctr r12 | same
 8 7c0c0378 mr r12,r0 | same
 9 3d8c001e addis r12,r12,0x1e | same
10 818c6de4 / 818c6e64 lwz r12,0x6de4 / 0x6e64 (r12): EA = (0xd08 | 0xc88) + 0x1e0000 + disp = 0x1e7aec in BOTH
11 4e800420 bctr | same
Differing words: 6 and 10 only; each displacement is +0x80 = the stub's own address shift (0xd00->0xc80), so the absolute EA is identical (sign-extended 16-bit displacements).
Slot contents (segment-mapped from each image, __DATA 0x1d9000, fileoff 0x1d9000): 0x1d9000 = 0x8fe01000 and 0x1e7aec = 0x00000000 in both images. Every word explained; r11 is never read.
