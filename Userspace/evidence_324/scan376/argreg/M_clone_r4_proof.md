# glprog `std::string::_Rep::_M_clone` r4 (STOCKONLY r4) -- normal path PROVEN-static; EH-pad premise now DECODED (see below)

Stock `__ZNSs4_Rep8_M_cloneERKSaIcEm` @0x97c16674 forwards r4 (allocator ref) to `_S_create` @0x97c16430; rebuilt `_M_clone` @0xb9d90 passes r3,r5 only.

## Normal path
Stock `_S_create` (FDE1 0x97c16430..0x97c165cc, FDE2 0x97c165cc..0x97c16674): the only read of r4 is `cmpwi cr7,r4,0xffff` @0x97c16650.
Every other block exits via 0x97c16660 without reading r4. So r4 is not a normal-path input.

## EH premise (decoded from __eh_frame + __gcc_except_tab with lsda_decode.py; no longer inferred from "grep count 0")
Stock (/tmp/gm/bins/stock/libGLProgrammability.dylib):
 FDE 0x97c165cc len 0xa8, LSDA 0xa7b7e47c: call-site [0x97c16634,0x97c1664c) -> **landing pad 0x97c16650, action 3**; [0x97c16658,0x97c16660) no pad.
 FDE 0x97c16430 len 0x19c, LSDA 0xa7b7e434: pads 0x97c1659c (x2), 0x97c1657c.
 => 0x97c16650 IS a landing-pad entry; r4 there is the unwinder's handler selector (cmp 0xffff = catch-all/cleanup dispatch, else rethrow 0x97c23700,
    else 0x97c23940).
Rebuilt (/tmp/gm/bins/head3xx6/libGLProgrammability.dylib = the image the h6 dump addresses match; same __text layout 0x1b60/0xb9d90):
 FDE 0x1cfc len 0xa8, LSDA 0xea640: call-site [0x1d64,0x1d7c) -> pad 0x1d80, action 3; [0x1d88,0x1d90) no pad.
 FDE 0x1b60 len 0x19c, LSDA 0xea5f8: pads 0x1ccc (x2), 0x1cac.
 Rebuilt pad body @0x1d80: `cmpwi cr7,r4,0xffff; beq 0x1d8c; bl 0xc1f20 (resume); 0x1d8c: bl 0x2790` -- same shape.
 Pad offsets inside each FDE match stock exactly (0x84 / 0x16c / 0x14c; call-site starts/lengths identical).
 CORRECTION of my earlier note: I wrote "rebuilt _S_create reads no r4"; that scan stopped at the FDE1 end (0x1cd8) and missed the FDE2 pad at 0x1d80,
 which does read r4 (selector). Both images therefore carry the same EH data and the same selector read.

## Classification
Both images: r4 is read only inside an EH landing pad, where it is supplied by the unwinder (selector), identically in both builds; it is not a corpus-C input.
Row falls under the EH-pad rule: normal path PROVEN-static (this file); the pad block itself still needs forced-landing / real-throw coverage from H
before the row is counted strict. Not counted strict from this file alone. No deviation: the rebuilt carries equivalent EH tables.
Caveat: the rebuilt binary used is head3xx6 (address-matched to the h6 dump); an image built later should be re-checked with `python3 lsda_decode.py <dylib> <fn_va> <fn_va>`.
