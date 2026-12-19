#!/usr/bin/env python3
# TIntermediate::parseConstTree (stock glprog 97b9a170) graph specs (fork F, Dec 19). Root node vtable +8 = a REAL traverse function; the const traverser's callbacks (image data) run real.
def gen(name, doc, trav=None, root=True, kind=0, tyw=0, sz=0, extra=''):
    s = "# TIntermediate::parseConstTree (stock 97b9a170) %s (fork F, Dec 19): %s\n" % (name, doc)
    s += "type AEMAL 0x400\ntype NCPAGE 0x800\ntype NCPOOL 0x40 share\n  set 0x4 0x800\n  set 0xc 0x7\n  set 0x14 0x10\n  ptr 0x1c NCPAGE\ntype NCTD 0x10\n  ptr 0x0 NCPOOL\n"
    s += "type PCRREP 0x400\n  set 0x4 0x3f0\ntype PCSINK 0x10\n  ptr 0x0 PCRREP 100 +0xc\n  set 0x4 0x4\ntype PCOBJ 0x40\n  ptr 0x0 PCSINK\ntype PCARR 0x100\ntype PCTYPE 0x40\n  set 0x24 0x%x\n  set 0x8 0x%x\n  set 0x1c 0x%x\n" % (tyw, kind, sz)
    if trav:
        s += "type PCVT 0x40 share\n  fnq 0x0 1 0x10000\n  fnaddr 0x8 %s\n" % trav
        s += "type PCROOT 0x80\n  ptr 0x0 PCVT\n" + extra
    s += "func TIntermediate__parseConstTree\n  arg 0 ptr PCOBJ\n  arg 1 pick 5\n  arg 2 %s\n  arg 3 ptr PCARR\n  arg 4 ptr PCARR\n  arg 5 ptr PCOBJ\n  arg 6 ptr PCTYPE\n  arg 7 pick 0\n" % ('ptr PCROOT' if root and trav else 'pick 0')
    s += "gset SRD_a7b7ba1c &NCTD\n"
    open('fr_pct_%s.spec' % name, 'w').write(s)
gen('a', 'root node NULL: returns 0 at entry (97b9a308)', root=False)
gen('c', 'root = TIntermConstantUnion (real traverse): ParseConstantUnion callback, no error -> returns 0 (97b9a300)', 'TIntermConstantUnion__traverse')
gen('e', 'root = TIntermConstantUnion, type word +0x24 with array/size bits', 'TIntermConstantUnion__traverse', tyw=0x7f8000, kind=3, sz=4)
gen('f', 'root = TIntermBranch (child null): ParseBranch callback sets the error flag -> returns 1 (97b9a2f4)', 'TIntermBranch__traverse')
gen('g', 'root = TIntermLoop (children null): ParseLoop sets the error flag -> returns 1', 'TIntermLoop__traverse')
gen('h', 'root = TIntermSelection (children null): ParseSelection sets the error flag -> returns 1', 'TIntermSelection__traverse')
