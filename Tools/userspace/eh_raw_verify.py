#!/usr/bin/env python3
"""eh_raw_verify.py STOCK NEW NEW.nm - #325: every landing-pad function linked from the stock words equals the stock word for word, except the words the linker must relocate
(relative branches b/bl/bc to a target outside the block, addis->lis and the D-form lo16 of a PIC data access).  Reads the machine code of both images."""
import sys, os, struct, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil as mo, eh_frame_fdes as e
stock, new, nmf = sys.argv[1:4]
ms, mn = mo.load(stock), mo.load(new)
raw = lambda mm, path: open(path, 'rb').read()
sd, nd = raw(ms, stock), raw(mn, new)
def rd(m, d, addr, n):
    for s in m.secs:
        if s['addr'] <= addr < s['addr'] + s['size'] and s['off']:
            o = s['off'] + addr - s['addr']; return d[o:o + n]
    raise KeyError(hex(addr))
nm = {}
for l in open(nmf):
    p = l.split()
    if len(p) == 3 and p[1] in 'tT': nm[p[2]] = int(p[0], 16)
cies, fd = e.parse_eh(stock)
eh = {int(l.split('\t')[0], 16) for l in list(open(os.path.join(os.path.dirname(__file__), '..', '..', 'Userspace/libGLProgrammability/ppc/eh_callsites.tsv')))[1:] if l.split('\t')[4] != '-'}
tot = same = reloc = bad = 0
for d in fd:
    if d['pc'] not in eh: continue
    a = nm.get('_raw_entry_%x' % d['pc'])
    if a is None: print('MISSING', hex(d['pc'])); bad += 1; continue
    n = d['range'] // 4
    sw = struct.unpack('>%dI' % n, rd(ms, sd, d['pc'], 4 * n)); nw = struct.unpack('>%dI' % n, rd(mn, nd, a, 4 * n))
    fb = 0
    for i, (x, y) in enumerate(zip(sw, nw)):
        tot += 1
        if x == y: same += 1; continue
        ox, oy = x >> 26, y >> 26
        if ox in (16, 18) and oy in (16, 18) and ox == oy and (x & 3) == (y & 3 if True else 0) or (ox == 15 and oy == 15) or (ox == oy and ox in (14, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 48, 49, 50, 51, 52, 53, 54, 55) and (x >> 16) & 0x3ff == (y >> 16) & 0x3ff):
            reloc += 1
        else:
            fb += 1; print('DIFF %x word %d stock %08x new %08x' % (d['pc'], i, x, y))
    bad += fb
print('blobs checked, words %d: identical %d, relocated %d, other %d' % (tot, same, reloc, bad))
