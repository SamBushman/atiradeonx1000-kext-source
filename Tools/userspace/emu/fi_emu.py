#!/usr/bin/env python3
"""fi_emu.py DIR CMDS STOCK [ENTRY_HEX] - selfcheck_specs on a stripped image: the function entry is the row's address (the symbol-based func_of would return the enclosing symbol)."""
import sys, re
import solve_reach as sr
import selfcheck_specs as ss
orig = sr.Image.func_of
ent = int(sys.argv[4], 16) if len(sys.argv) > 4 else None
def fo(self, a): return (a, a + 0x2000)
sr.Image.func_of = fo
sys.argv = [sys.argv[0]] + sys.argv[1:4] + sys.argv[5:]
ss.main()
