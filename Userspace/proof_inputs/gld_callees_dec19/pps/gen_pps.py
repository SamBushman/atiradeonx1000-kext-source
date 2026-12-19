#!/usr/bin/env python3
# PaParseStrings (stock glprog 97badddc, ledger row 156) graph specs (fork F, Dec 19). NOT emulator-verified (the emulator has no gcall bootstrap): the bootstrap mirrors fr_ist_p.spec (InitProcess + global TPoolAllocator) plus gcall _InitPreprocessor (row 63) to create _cpp.
# args: strings (char**), lengths (int* or NULL), numStrings, freeSymbolsFlag, parseContext (AEPC-like: +4 symbol table, +8 info sink, +0x14 error count, +0x18, +0x60).
import sys
BOOT = """  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @X4 _InitPreprocessor
"""
def gen(name, doc, nstr=1, lens=None, flag=0, nullidx=None, text=''):
    s = "# PaParseStrings (stock 97badddc) imp row, %s (fork F, Dec 19): %s\n" % (name, doc)
    s += "type PPMAL 0x400\ntype PPREP 0x400\n  set 0x4 0x3f0\ntype PPSINK 0x10\n  ptr 0x0 PPREP 100 +0xc\n  set 0x4 0x4\n"
    s += "type PPEMP 0x10\n  set 0x0 0x%s\n" % text.encode().ljust(4, b'\0').hex()
    s += "type PPSTRS 0x20\n"
    for i in range(nstr):
        if i != nullidx: s += "  ptr 0x%x PPEMP\n" % (4 * i)
    s += "type PPLENS 0x10\n" + ''.join("  set 0x%x 0x%x\n" % (4 * i, v & 0xffffffff) for i, v in enumerate(lens or []))
    s += "type PPSYMT 0x10\ntype PPPC 0x80\n  ptr 0x4 PPSYMT\n  ptr 0x8 PPSINK\n"
    s += "func PaParseStrings\n" + BOOT
    s += "  arg 0 ptr PPSTRS\n  arg 1 %s\n  arg 2 pick %d\n  arg 3 pick %d\n  arg 4 ptr PPPC\n" % ('ptr PPLENS' if lens is not None else 'pick 0', nstr, flag)
    open('fr_pps_%s.spec' % name, 'w').write(s)
gen('a', 'one empty string, lengths NULL (defaultLength = strlen 0), flag 0: yyparse sees EOF', nstr=1)
gen('b', 'one empty string, explicit lengths {0}', nstr=1, lens=[0])
gen('c', 'two strings, second NULL: "Null shader source string" error + recover, lengths {0,0}', nstr=2, lens=[0, 0], nullidx=1)
gen('d', 'numStrings 0: skip the whole body', nstr=0)
gen('e', 'freeSymbolsFlag 1 after a failed parse (cpp+0x20 list empty)', nstr=1, lens=[0], flag=1)
gen('f', 'first length -1 (negative): yyparse not entered', nstr=1, lens=[-1])
