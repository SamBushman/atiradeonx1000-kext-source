# glprog `std::string::_Rep::_M_clone` r4 (STOCKONLY r4) -- PROVEN-static (coordinator accepted)

Stock `__ZNSs4_Rep8_M_cloneERKSaIcEm` @0x97c16674: `or r0,r4,r4` (0x97c16694), restores r4 from r0 at 0x97c166c0 (non-grow path) and
calls `_S_create` @0x97c16430 with r3=capacity, r4=allocator ref.
Stock `_S_create` @0x97c16430..0x97c16674 (145 instrs): the ONLY read of r4 is `cmpwi cr7,r4,0xffff` at 0x97c16650.
 - No instruction in the stock disassembly branches to 0x97c16650 (grep count 0); the preceding block ends `b 0x97c16660` (0x97c1664c).
   It is therefore reachable only as an exception landing pad (via EH tables); there r4 is the unwinder's selector, not the allocator argument.
 - Every normal-path block exits through 0x97c16660 without reading r4; r4 is never read on any non-EH path.
Rebuilt `_S_create` @0x1b60 (this dump, h6 libGLProgrammability): 104 lines, ZERO mentions of r4. The rebuilt landing-pad-like tail
(0x1ccc: `or r30,r3,r3; or r3,r30,r30; bl 0xc1f20`) does not compare r4 at all.
Rebuilt `_M_clone` @0xb9d90 passes r3,r5 only (r4 never touched), matching.

Conclusion: the allocator argument (empty std::allocator<char>) is never a normal-path input to stock `_S_create`, so the rebuilt dropping it is
behaviour-identical on normal paths.
EH-dependence caveat (stated, not hidden): the stock claim that 0x97c16650 is a landing pad rests on "no direct branch + EH-only reachability"
(not on a decoded gcc_except_table). Rebuilt side: independent of EH, since its `_S_create` reads no r4 on any path; whether the rebuilt image
carries EH tables was NOT checked (not needed for this row, but unestablished). Exception-path behaviour of the two builds is not compared here.
