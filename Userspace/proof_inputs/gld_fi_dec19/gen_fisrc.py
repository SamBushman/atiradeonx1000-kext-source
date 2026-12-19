#!/usr/bin/env python3
# fpilTranslateSource (stock gld 0x3f1c0) and fpilTranslateSourceWithSwizzle (0x3f4e0) graph specs (fork F, Dec 19). translator = 0x38-byte object (flags +0x14, error +0x24 (translator[9])); program at translator[0] (+0x24 param-table base, +0x10 temp base); source word at irSource.
import itertools
def src(name, fn, srcword, w1, ptype, tflags, sel=0):
    # ptype = param-kind nibble stored at program+idx*8 (kind 0 branch of fpilTranslateSource)
    s = '# %s (stock gld) %s (fork F, Dec 19): src word 0x%x, +4 word 0x%x, param kind %d, translator flags 0x%x\n' % (fn, name, srcword, w1, ptype, tflags)
    s += 'type FSPROG 0x200\n  set 0x10 4\n  set 0x24 0\n  set 0x100 0x%x\n' % ((ptype << 16) | (3 if ptype == 7 else 0))
    s += 'type FSTR 0x40\n  ptr 0x0 FSPROG\n  set 0x14 0x%x\n  set 0x20 0x8\n' % tflags
    s += 'type FSIR 0x10\n  set 0x0 0x%x\n  set 0x4 0x%x\n' % (srcword, w1)
    s += 'type FSOUT 0x20\ntype FSSEL 0x10\n  set 0x0 0x%x\n' % sel
    s += 'func %s\n  arg 0 ptr FSTR\n  arg 1 ptr FSIR\n  arg 2 ptr FSOUT\n  arg 3 ptr FSOUT\n' % fn
    if fn.endswith('Swizzle'): s += '  arg 4 ptr FSSEL\n'
    s += '  gptr @TR FSTR 100\n  gwatchp @TR - 0x24 1\n'
    open('fr_%s_%s.spec' % ('fpilsrc' if fn.endswith('Source') else 'fpilsw', name), 'w').write(s)
i = 0
# fpilTranslateSource: kind 0 with param kinds 1,2,3,5,7,4(default); other kinds; component-count flag variants
for pk in (1, 2, 3, 5, 7, 4):
    src('k0p%d' % pk, 'fpilTranslateSource', 0x0, 0x20, pk, 0)
for kind in (0x1000000, 0x800000, 0x1800000, 0x2000000):
    src('kind%x' % kind, 'fpilTranslateSource', kind | 6, 0, 0, 0)
for fl in (0x20000000,):
    for cc in range(4):
        src('cc%d' % cc, 'fpilTranslateSource', 0x800000 | (cc << 12) | (1 << 27) | 0x3fc000, 0, 0, fl)
src('neg', 'fpilTranslateSource', 0x800000 | (1 << 27), 0, 0, 0)
for sel in (0, 0x1234, 0xfff0):
    src('sw%x' % sel, 'fpilTranslateSourceWithSwizzle', 0x800000 | (1 << 27), 0, 0, 0, sel)
src('swbad', 'fpilTranslateSourceWithSwizzle', 0x2000000, 0, 0, 0, 0x4321)   # source kind unknown -> error return path
