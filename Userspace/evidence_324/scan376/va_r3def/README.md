# Six VA functions: where r3 comes from at return (G, Dec 20)
`r3def.py DIS ENTRY NAMES` walks the CFG from the entry (true extent = everything the entry reaches), finds every return site (blr, conditional blr, tail b, bctr) and, per site, the instructions that can last define r3 on any path reaching it.
Result for ava_render_brightness_contrast_pass, ava_render_hue_saturation_pass, ava_render_deinterlace_pass, ava_render_subpicture_pass, ava_emit_deint_enable_packet, ava_render_pass_47
(r3def_six_va.txt): in BOTH stock and head3xx7 each function has exactly ONE return site (the final blr) and r3 there is defined only by `bl _IOConnectMapMemory` (the last call on every path; no li/mr/lwz/arith writes r3 after it).
Stock extents (reached instructions): 241/297/377/284/100/216; head3xx7: 531/702/772/699/236/462 (the -O0-style head code is about 2x longer; same call/return structure).
Verdict (b) for all six: r3 is the return of the last callee `_IOConnectMapMemory` (scratch, not defined by the function itself) in both images.
