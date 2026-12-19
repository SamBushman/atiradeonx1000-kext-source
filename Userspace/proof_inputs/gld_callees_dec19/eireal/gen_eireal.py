#!/usr/bin/env python3
# NOTE (Dec 19): gb_build depth limit 6 (FNFUZZ_GDEPTH): the aggregate vtable types EICHV/EICH2V are `share` and referenced first from the initializer node.
# generator for fr_ei_*.spec: TParseContext::executeInitializer (stock 97b9db6c), fork F, Dec 19
import sys

HDR = """type AEMAL 0x400
type NCPAGE 0x800
type NCPOOL 0x40 share
  set 0x4 0x800
  set 0xc 0x7
  set 0x14 0x10
  ptr 0x1c NCPAGE
type NCTD 0x10
  ptr 0x0 NCPOOL
type AEREP 0x40
  set 0x0 0x3
  set 0x4 0x3
  set 0xc 0x61626300
type AETXT 0x10
  ptr 0x4 AEREP 100 +0xc
type AEKEY 0x40
  set 0x0 0x3
  set 0x4 0x3
  set 0xc 0x78797a00
type AETXT2 0x10
  ptr 0x4 AEKEY 100 +0xc
type AERRREP 0x400
  set 0x4 0x3f0
type AESINK 0x10
  ptr 0x0 AERRREP 100 +0xc
  set 0x4 0x4
type AEH 0x20 share
  ptr 0x8 AEH
  ptr 0xc AEH
type AELV 0x20
  ptr 0x0 NCPOOL
  ptr 0x4 AEH
type AEARR 0x10 share
  ptr 0x0 AELV
type AESYMT 0x10
  ptr 0x0 AEARR
  ptr 0x4 AEARR 100 +0x4
type EIIM 0x100
  ptr 0x0 AESINK
type EIPC 0x40
  ptr 0x0 EIIM
  ptr 0x4 AESYMT
  ptr 0x8 AESINK
"""
def gen(name, doc, pt=(3,0,1,0,0,0,0), body='', text=None, found=False, ud=False, key=None, two=False):
    h = HDR
    if text: h = h.replace("0x61626300", "0x" + text.encode().ljust(4, b'\0').hex())
    if found:
        h = h.replace("type AEH 0x20 share\n  ptr 0x8 AEH\n  ptr 0xc AEH\n", "type AEH 0x20 share\n  ptr 0x4 AEN\n  ptr 0x8 AEN\n  ptr 0xc AEN\ntype AEN 0x20 share\n  ptr 0x4 AEH\n  ptr 0x14 AEREP 100 +0xc\n  ptr 0x18 AESYM\ntype AESYMCA 0x40\ntype AESYM 0x80\n  ptr 0x38 AESYMCA\n")
    if found == 'other': h = h.replace('ptr 0x14 AEREP 100 +0xc', 'ptr 0x14 AEKEY 100 +0xc')
    if two:   # two symbol-table levels: level 0 holds the found node, the LAST level (searched first) is an empty tree -> the lookup loop 97b9e778/e7b8 steps down one level
        h = h.replace("type AEARR 0x10 share\n  ptr 0x0 AELV\n", "type AEH0 0x20 share\n  ptr 0x8 AEH0\n  ptr 0xc AEH0\ntype AELV1 0x20\n  ptr 0x0 NCPOOL\n  ptr 0x4 AEH0\ntype AEARR 0x10 share\n  ptr 0x0 AELV\n  ptr 0x4 AELV1\n")
        h = h.replace("ptr 0x4 AEARR 100 +0x4", "ptr 0x4 AEARR 100 +0x8")
    s = "# TParseContext::executeInitializer (stock 97b9db6c) imp row, %s (fork F, Dec 19): %s\n" % (name, doc) + h
    s += "type EIPT 0x20\n" + ''.join("  set 0x%x 0x%x\n" % (4*i, v) for i, v in enumerate(pt) if not (ud and i == 5))
    if ud:
        s += "  ptr 0x14 EIUD\ntype EIUDV 0x100\n  fnqp 0x18 5 AETXT\ntype EISTRUCT 0x40 share\ntype EIUD 0x20\n  ptr 0x0 EIUDV\n  ptr 0x8 EISTRUCT\n"
    s += body
    s += "func TParseContext__executeInitializer\n  arg 0 ptr EIPC\n  arg 1 pick 0x50000\n  arg 2 ptr AETXT\n  arg 3 ptr EIPT\n  arg 4 ptr EIIN\n  arg 5 ptr EIOUT\ngset SRD_a7b7ba1c &NCTD\n"
    open('fr_ei_%s.spec' % name, 'w').write(s)
def init(bits=0x180800, cu=False, agg=0, sym=False, ud=False, bt=3, trav=None):
    """initializer node + out param.  bits = TType bits copied by the real getType; cu = getAsConstantUnion returns a node; agg: 0 none, 1 aggregate with one const child, 2 with two children; sym = getAsSymbolNode returns a symbol node"""
    t = "type EIOUT 0x10\n"
    if cu:
        t += "type EICA 0x40\ntype EICU 0x80\n  ptr 0x30 EICA\n"
    if agg:
        t += "type EICHV 0x100 share\n  fnqp 0x14 9 EICH2\ntype EICH2V 0x100 share\n  fnqp 0x18 10 EICU2\ntype EICU2 0x80\n  ptr 0x30 EICA\n"
        t += "type EICA 0x40\ntype EICH2 0x20\n  ptr 0x0 EICH2V\ntype EICH 0x20\n  ptr 0x0 EICHV\n"
        t += "type EISEQP 0x20\n  ptr 0x4 EICHP\n  ptr 0x8 EICHP 100 +%d\n" % (4 * agg)
        t += "type EICHP 0x10 share\n  ptr 0x0 EICH\n  ptr 0x4 EICH\n"
        t += "type EIAGV 0x100\n  fnqp 0x64 8 EISEQP\ntype EIAG 0x40\n  ptr 0x0 EIAGV\n"
    if sym:
        t += "type EISYV 0x100\n  fnqp 0x60 11 AETXT2\ntype EISYN 0x80\n  ptr 0x0 EISYV\n"
    t += "type EIINV 0x100\n" + ("  fnq 0x0 1 0x10000\n  fnaddr 0x8 %s\n" % trav if trav else "") + "  fnaddr 0x38 TIntermTyped__getType\n  fnq 0x40 6 %d\n  fnq 0x48 7 3\n  fnq 0x4c 12 0\n  fnq 0x50 13 0\n  fnq 0x54 14 0\n  fnq 0x58 15 0\n  fnq 0x5c 16 0\n" % bt
    t += "  fnqp 0x18 2 EICU\n" if cu else "  fnq 0x18 2 0\n"
    t += "  fnqp 0x1c 3 EIAG\n" if agg else "  fnq 0x1c 3 0\n"
    t += "  fnqp 0x28 4 EISYN\n" if sym else "  fnq 0x28 4 0\n"
    t += "type EIIN 0x80\n" + ("  ptr 0x70 EICHV\n  ptr 0x74 EICH2V\n" if agg else "") + "  ptr 0x0 EIINV\n" + ("  ptr 0x30 EICA\n" if trav else "") + "  set 0x2c 0x%x\n" % bits
    if ud: t += "  ptr 0x10 EISTRUCT\n"
    return t

CU = 'TIntermConstantUnion__traverse'; BR = 'TIntermBranch__traverse'
for nm, doc, pt, kw in [
  ('g', 'qual 2, types match, aggregate one child', (3,2,1,0,0,0,0), dict(bits=0x4180800, agg=1)),
  ('h', 'qual 2, types match, aggregate two children', (3,2,1,0,0,0,0), dict(bits=0x4180800, agg=2)),
  ('mxg', 'qual 2, matrix2 aggregate initializer', (3,2,2,1,0,0,0), dict(bits=0x4181400, agg=1)),
  ('u3', 'qual 2 aggregate initializer with a struct userDef', (3,2,1,0,0,0,0), dict(bits=0x4180800, agg=1, ud=True))]:
    for sfx, trav, what in (('r0', CU, 'REAL parseConstTree over a TIntermConstantUnion root -> returns 0'), ('r1', BR, 'REAL parseConstTree over a TIntermBranch root (ParseBranch sets the error flag) -> returns 1')):
        kw2 = dict(kw, trav=trav)
        gen(nm + sfx, doc + ' (' + what + ')', pt=pt, body=init(**kw2), ud=kw.get('ud', False))
