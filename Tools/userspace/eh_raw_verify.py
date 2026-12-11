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
import json
eh |= {int(x, 16) for x in json.load(open(os.path.join(os.path.dirname(__file__), 'link_config', 'glprog.json'))).get('eh_raw_extra', [])}
led = {}
for l in open(os.path.join(os.path.dirname(__file__), '..', '..', 'Userspace/libGLProgrammability/ppc/ledger.tsv')):
    f = l.rstrip('\n').split('\t')
    if len(f) > 3 and f[0].startswith('0x'): led[int(f[0], 16)] = f[2]
def newaddr(t):
    # where the stock address t (a branch target outside the block being compared) is in the new image: a raw entry, or the function the ledger names there
    for k in ('_raw_entry_%x' % t, led.get(t), '_' + led.get(t, '?')):
        if k in nm: return nm[k]
    return None
tgt_ok = tgt_chk = tgt_unmapped = 0
tot = same = reloc = bad = 0
for d in fd:
    if d['pc'] not in eh: continue
    a = nm.get('_raw_entry_%x' % d['pc'])
    if a is None: print('MISSING', hex(d['pc'])); bad += 1; continue
    n = d['range'] // 4
    sw = struct.unpack('>%dI' % n, rd(ms, sd, d['pc'], 4 * n)); nw = struct.unpack('>%dI' % n, rd(mn, nd, a, 4 * n))
    fb = 0
    lo_, hi_ = d['pc'], d['pc'] + d['range']
    for i, (x, y) in enumerate(zip(sw, nw)):
        tot += 1
        if x == y: same += 1; continue
        ox, oy = x >> 26, y >> 26
        # only the field the linker fills in may differ: the displacement of b / bc (opcode, BO/BI, AA and LK equal), the 16-bit immediate of addis / addi / D-form loads and stores
        # (opcode, rD/rS and rA equal; addis may become lis: the linker materialises the PIC-relative address as an absolute one); everything else is a difference
        if (ox == 18 and oy == 18 and (x & 0xfc000003) == (y & 0xfc000003)) or (ox == 16 and oy == 16 and (x & 0xffff0003) == (y & 0xffff0003)) or \
           (ox == 15 and oy == 15 and (x >> 21) == (y >> 21) and ((y >> 16) & 31) in (0, (x >> 16) & 31)) or \
           (ox == oy and ox in (14, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 48, 49, 50, 51, 52, 53, 54, 55) and (x >> 16) == (y >> 16)):
            reloc += 1
            if ox in (16, 18) and not x & 2:      # relative b / bc / bl: the target must be the same function
                li = (x & 0x03fffffc) if ox == 18 else (x & 0xfffc)
                if ox == 18 and li & 0x02000000: li -= 0x04000000
                if ox == 16 and li & 0x8000: li -= 0x10000
                t = d['pc'] + 4 * i + li; t2 = a + 4 * i + (((y & 0x03fffffc) if ox == 18 else (y & 0xfffc)) - (0x04000000 if ox == 18 and y & 0x02000000 else 0) - (0x10000 if ox == 16 and y & 0x8000 else 0))
                if lo_ <= t < hi_: tgt_chk += 1; fb += 0 if t2 - a == t - d['pc'] else 1; (print('DIFF %x word %d internal branch moved' % (d['pc'], i)) if t2 - a != t - d['pc'] else None)
                else:
                    na = newaddr(t)
                    if na is None: tgt_unmapped += 1
                    else:
                        tgt_chk += 1
                        if na != t2: fb += 1; print('DIFF %x word %d branch to %x: new %x, expected %x' % (d['pc'], i, t, t2, na))
        else:
            fb += 1; print('DIFF %x word %d stock %08x new %08x' % (d['pc'], i, x, y))
    bad += fb
print('branch targets checked %d, not mapped (imports via stubs) %d' % (tgt_chk, tgt_unmapped))
print('blobs checked, words %d: identical %d, relocated %d, other %d' % (tot, same, reloc, bad))
