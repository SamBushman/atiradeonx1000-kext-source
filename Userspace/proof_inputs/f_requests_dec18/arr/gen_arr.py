#!/usr/bin/env python3
# NOTE (Dec 19): fnfuzz.c gb_build leaves nodes deeper than FNFUZZ_GDEPTH (default 6) zero-filled; the vtable types AESV/AETV are therefore `share` and referenced first from the parseContext (depth 1).
# generator for fr_arr_*.spec (fork F, Dec 19): TParseContext::arrayErrorCheck (stock 97b9c180) variants
import sys
POOL = """type AEMAL 0x400
type NCPAGE 0x800
type NCPOOL 0x40 share
  set 0x4 0x800
  set 0xc 0x7
  set 0x14 0x10
  ptr 0x1c NCPAGE
type NCTD 0x10
  ptr 0x0 NCPOOL
"""
BASE = """type AEREP 0x40
  set 0x0 0x%(tl)x
  set 0x4 0x%(tl)x
  set 0x8 0x%(rc)x
  set 0xc 0x%(tx)s
type AETXT 0x10
  ptr 0x4 AEREP 100 +0xc
type AERRREP 0x400
  set 0x4 0x3f0
type AESINK 0x10
  ptr 0x0 AERRREP 100 +0xc
  set 0x4 0x4
type AEPC 0x40
%(pcv)s  ptr 0x4 AESYMT
  ptr 0x8 AESINK
type AEINT 0x10
  set 0x0 %(sz)s
type AEUN 0x100
  fnq 0x40 2 %(bt)s
type AEUNOBJ 0x80
  ptr 0x0 AEUN
  ptr 0x30 AEINT
type AENODEV 0x100
  fnqp 0x18 1 AEUNOBJ
type AENODE 0x10
  ptr 0x0 AENODEV
"""
# existing-symbol tree
SYMS = """type AESV 0x100 share
  fnq 0x10 3 %(isvar)s
type AETV 0x100 share
  fnq 0x38 4 %(isarr)s
type AETY 0x20 share
  ptr 0x0 AETV
type AESYM 0x80
  ptr 0x0 AESV
  ptr 0xc AETV
  set 0x10 %(esz)s
  set 0x14 %(estr)s
  set 0x30 %(ebits)s
%(lst)stype AEN 0x20 share
  ptr 0x4 AEH
  ptr 0x14 AEREP 100 +0xc
  ptr 0x18 AESYM
type AEH 0x20 share
  ptr 0x4 AEN
  ptr 0x8 AEN
  ptr 0xc AEN
"""
EMPTYH = "type AEH 0x20 share\n  ptr 0x8 AEH\n  ptr 0xc AEH\n"
def gen(name, doc, q=0, arr=0, ty=3, text='abc', ud=0, node='ok', bt=2, sz=4, found=False, two=False, isvar=1, isarr=1, esz=0, estr=0, ebits=0, lst=None, rc=0):
    tx = text.encode().ljust(4, b'\0'); tx = tx.hex() if len(text) < 4 else None
    # text longer than 3 chars: use two words
    rep = ""
    if len(text) <= 3: wordsets = "  set 0xc 0x%s\n" % text.encode().ljust(4, b'\0').hex()
    else:
        b = text.encode().ljust(8, b'\0'); wordsets = "  set 0xc 0x%s\n  set 0x10 0x%s\n" % (b[:4].hex(), b[4:8].hex())
    s = "# TParseContext::arrayErrorCheck (stock 97b9c180) imp row, %s (fork F, Dec 19): %s\n" % (name, doc) + POOL
    s += BASE % dict(tl=len(text), tx=text.encode().ljust(4, b'\0')[:4].hex(), sz=sz, bt=bt, rc=rc & 0xffffffff, pcv=('  ptr 0x10 AESV\n  ptr 0x14 AETV\n' + ('  ptr 0x18 AELST\n' if lst is not None else '') if found else ''))
    if len(text) > 3:
        s = s.replace("  set 0xc 0x%s\n" % text.encode().ljust(4, b'\0')[:4].hex(), wordsets)
    if found:
        s += ('type AELST 0x40 share\n  set 0x1c %d\n' % lst) if lst is not None else ''
        s += SYMS % dict(isvar=isvar, isarr=isarr, esz=esz, estr=estr, ebits=ebits, lst=('  ptr 0x3c AELST\n' if lst is not None else ''))
    else: s += EMPTYH
    s += "type AELV 0x20\n  ptr 0x0 NCPOOL\n  ptr 0x4 AEH\n"
    if two:
        s += "type AEH0 0x20 share\n  ptr 0x8 AEH0\n  ptr 0xc AEH0\ntype AELV0 0x20\n  ptr 0x0 NCPOOL\n  ptr 0x4 AEH0\n"
        s += "type AEARR 0x10 share\n  ptr 0x0 AELV0\n  ptr 0x4 AELV\n"
        s += "type AESYMT 0x10\n  ptr 0x0 AEARR\n  ptr 0x4 AEARR 100 +0x8\n"
    else:
        s += "type AEARR 0x10 share\n  ptr 0x0 AELV\ntype AESYMT 0x10\n  ptr 0x0 AEARR\n  ptr 0x4 AEARR 100 +0x4\n"
    if ud: s += "type AEUDV 0x100\n  fnqp 0x18 5 AETXT\ntype AESTRUCT 0x40\ntype AEUD 0x20\n  ptr 0x0 AEUDV\n  ptr 0x8 AESTRUCT\n"
    s += "func TParseContext__arrayErrorCheck\n  arg 0 ptr AEPC\n  arg 1 pick 0x50000\n  arg 2 ptr AETXT\n"
    s += "  arg 3 pick %d\n  arg 4 pick %d\n  arg 5 pick 1\n  arg 6 pick 0\n  arg 7 pick %d\n" % (ty, q, arr)
    s += "  arg 8 %s\n  arg 9 pick 0\n" % ("ptr AEUD" if ud else "pick 0")
    s += "  arg 10 %s\n" % ("ptr AENODE" if node == 'ok' else "pick 0")
    s += "gset SRD_a7b7ba1c &NCTD\n"
    open('fr_arr_%s.spec' % name, 'w').write(s)
gen('a', 'new symbol, constant size 4, empty level (insert path)')
gen('b', 'new symbol, no size node (unsized array)', node=None)
gen('c', 'size node basic type 3 (not int): error array size must be a constant integer', bt=3)
gen('d', 'size node constant 0: error', sz=0)
gen('e', 'qualifier 3 (array of arrays / invalid qualifier) error, no struct', q=3)
gen('f', 'array flag set (arrays of arrays) error', arr=1)
gen('g', 'reserved name gl_x: reservedErrorCheck error return', text='gl_x')
gen('h', 'type void (0): voidErrorCheck error after insert', ty=0)
gen('i', 'two levels, symbol absent', two=True)
gen('j', 'found symbol, not a variable', found=True, isvar=0)
gen('k', 'found symbol variable, not an array', found=True, isarr=0)
gen('l', 'found array symbol, size already set (existing[4] >= 1)', found=True, esz=3)
gen('m', 'found array symbol, size 0 (redeclare path)', found=True, esz=0)
gen('n', 'struct userDef with qualifier 3 (error path with struct)', q=3, ud=1)
gen('o', 'new symbol with struct userDef', ud=1)
gen('p', 'name rep unshareable (refcount -1): the string copy clones, old refcount 0 -> _M_destroy', rc=-1)
gen('q', 'found array, existing size 0, types match, no redeclared list', found=True, ebits=0x180a00)
gen('r', 'found array, types match, list node index 1 (updated)', found=True, ebits=0x180a00, lst=1)
gen('s', 'found array, types match, list node index 9 > 4 (higher index error)', found=True, ebits=0x180a00, lst=9)
gen('u', 'found array, types do not match', found=True, ebits=0x0)
gen('v', 'found array, types match, struct userDef', found=True, ebits=0x180a00, ud=1)
gen('w', 'FORCED-ARM: map insert_unique stubbed (97c30be0=c2580) to report inserted=false -> the INTERNAL ERROR inserting new symbol arm (unreachable naturally: find just missed the key); labelled forced-arm (stock-side STUBFN of a callee, same for sc/rot)')
