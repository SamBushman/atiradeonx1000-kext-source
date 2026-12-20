# dyld_stub_binding_helper (GLDriver) head3xx6 -> head3xx7: full static decode (fork G, Dec 20)
Images: head3xx6 `1d30c6ac1285b5eb519e320d51bb53b2` (stub at 0xd00), head3xx7 `20782dd9f79c8d4312cc3d0e5a267a35` (stub at 0xc80); stock `5d63b5e3d86e770daa6aee657bc784c2` (stub at 0x1740) for context. Tool: `stubdecode.py` (self-contained; Mach-O/fat parser, exact PowerPC semantics, 16-bit displacements sign-extended). Outputs: `stubdecode_out.txt` (6 vs 7), `stubdecode_stock.txt`, `control_perturbed.txt`.
## Per-instruction (head3xx6 | head3xx7 raw words)
| # | h6 addr | h7 addr | word h6 | word h7 | instruction | note |
|0|d00|c80|7c0802a6|7c0802a6|mfspr r0,lr|save lr|
|1|d04|c84|429f0005|429f0005|bcl 20,31,+4|lr = next insn (PIC base); the word is relative and identical|
|2|d08|c88|7d8802a6|7d8802a6|mfspr r12,lr|r12 = PIC base (h6 0xd08, h7 0xc88)|
|3|d0c|c8c|7c0803a6|7c0803a6|mtspr lr,r0|restore lr|
|4|d10|c90|7d806378|7d806378|or r0,r12,r12|r0 = PIC base|
|5|d14|c94|3d8c001e|3d8c001e|addis r12,r12,0x1e|r12 = base + 0x1e0000|
|6|d18|c98|818c82f8|**818c8378**|lwz r12,disp(r12)|disp -32008 (h6) vs -31880 (h7): +0x80. EA = 0x1e0d08-0x7d08 = 0x1e0c88-0x7c88 = **0x1d9000** in both (= `__dyld` section, word holds 0x8fe01000 in both files)|
|7|d1c|c9c|7d8903a6|7d8903a6|mtspr ctr,r12|ctr = *(0x1d9000) (dyld's lazy-binding entry point)|
|8|d20|ca0|7c0c0378|7c0c0378|or r12,r0,r0|r12 = PIC base again|
|9|d24|ca4|3d8c001e|3d8c001e|addis r12,r12,0x1e| |
|10|d28|ca8|818c6de4|**818c6e64**|lwz r12,disp(r12)|disp 28132 (h6) vs 28260 (h7): +0x80. EA = 0x1e0d08+0x6de4 = 0x1e0c88+0x6e64 = **0x1e7aec** in both (= first word of `__data`, symbol `dyld__mach_header`, 0 in the file)|
|11|d2c|cac|4e800420|4e800420|bctr|jump to ctr; r11 (the lazy-pointer address passed by the symbol stub) and r3..r10 are untouched; r0/r12 clobbered, lr restored|
Differing raw words: exactly 2 of 12 (#6, #10). Each moved by +0x80 = (old stub address - new stub address) = the PIC-base shift; the two effective addresses are bit-identical in the two images (0x1d9000, 0x1e7aec) and the two slots hold the same contents in both files (0x8fe01000 / 0). The other 10 words are bit-identical.
## Linkage (why the stub address itself may move)
All 86 `__la_symbol_ptr` entries of each image initially hold the stub address (h6: 86 x 0xd00; h7: 86 x 0xc80), so every lazy binding enters the helper at its own image's stub; nothing else addresses it. The stub is reached via `bctr` with r11 = the lazy pointer address (the symbol stubs set r11, the helper does not read it).
## Stock context (not part of the head3xx6->7 change)
Stock stub (0x1740, 87 lazy pointers) has the identical instruction sequence; only the section layout differs: stock `__dyld` is at 0x1e8740 and `__data` starts at 0x1d9000; the head images have `__dyld` at 0x1d9000 and `__data` at 0x1e7aec. In both layouts the stub loads `*(__dyld+0)` into ctr and `*(__data+0)` into r12: same two slots by role.
## Negative control
`--perturb 6:4` (+4 on word #6's displacement) moves the EA from 0x1d9000 to 0x1d9004: the checker output changes (control_perturbed.txt). Reproduce: `python3 stubdecode.py <h6 image> <h7 image>` (images on G5: swap_head/head3xx6/gld_ATIRadeonX1000GLDriver, swap_head/head3xx7/...).
## Basis
Static, per word: 12/12 words decoded; 10 identical; 2 differ by the PIC shift with exactly equal EAs and equal slot roles. Proposed label: PROVEN-STATIC (no fuzz needed). H to re-derive independently from the two images with its own decoder.
