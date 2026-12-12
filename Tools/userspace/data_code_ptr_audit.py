#!/usr/bin/env python3
"""data_code_ptr_audit.py MACHO LEDGER.tsv - every 4-byte word of every non-code section (and, when --text-const, of the __TEXT constant sections) of a big-endian
32-bit Mach-O whose value is an address inside __TEXT,__text, classified against the corpus ledger (stock address, size, name):
  START      = the first byte of a ledger function (the rebuilt link resolves it to that function's symbol)
  MID        = strictly inside a ledger function (the link can only express it as function+offset: a code pointer that lands in the wrong place once the function is recompiled)
  UNOWNED    = inside __text but in no ledger function
Only __DATA sections are scanned (the __TEXT constant tables hold numbers, not code pointers). Prints one row per word (section, offset, value, class, function) for MID and UNOWNED, and totals. A MID word that is a real code pointer is a defect class (#330)."""
import sys, struct, bisect
p, led = sys.argv[1:3]
d = open(p, 'rb').read()
if struct.unpack('>I', d[:4])[0] == 0xcafebabe:
    for i in range(struct.unpack('>I', d[4:8])[0]):
        cpu, sub, off, size, al = struct.unpack('>5I', d[8 + 20 * i:28 + 20 * i])
        if cpu == 18: d = d[off:off + size]; break
nc = struct.unpack('>I', d[16:20])[0]; q = 28; secs = []
for _ in range(nc):
    c, cs = struct.unpack('>II', d[q:q + 8])
    if c == 1:
        ns = struct.unpack('>I', d[q + 48:q + 52])[0]; r = q + 56
        for _ in range(ns):
            nm = d[r:r + 16].rstrip(b'\0').decode(); sg = d[r + 16:r + 32].rstrip(b'\0').decode()
            a, sz, off = struct.unpack('>3I', d[r + 32:r + 44]); fl = struct.unpack('>I', d[r + 64:r + 68])[0]; r += 68
            secs.append((sg, nm, a, sz, off, fl))
    q += cs
text = next(s for s in secs if s[1] == '__text'); t0, t1 = text[2], text[2] + text[3]
fs = []
for l in open(led):
    f = l.rstrip('\n').split('\t')
    if len(f) > 4 and f[0].startswith('0x'): fs.append((int(f[0], 16), int(f[1]), f[2]))
fs.sort(); st = [a for a, s, n in fs]
tot = {'START': 0, 'MID': 0, 'UNOWNED': 0}; rows = []
for sg, nm, a, sz, off, fl in secs:
    if sg != '__DATA' or nm == '__text' or (fl & 0xff) in (1, 0xc, 0x6, 0x7, 0x8) or off == 0 or nm in ('__cstring', '__literal4', '__literal8'): continue
    for o in range(0, sz - 3, 4):
        v = struct.unpack('>I', d[off + o:off + o + 4])[0]
        if not t0 <= v < t1 or v & 3: continue   # a code pointer is 4-aligned; odd values are constants
        i = bisect.bisect_right(st, v) - 1
        if i >= 0 and fs[i][0] == v: tot['START'] += 1; continue
        if i >= 0 and v < fs[i][0] + fs[i][1]: tot['MID'] += 1; rows.append((sg + ',' + nm, o, v, 'MID', fs[i][2], fs[i][0]))
        else: tot['UNOWNED'] += 1; rows.append((sg + ',' + nm, o, v, 'UNOWNED', '-', 0))
for r in rows: print('%s\t+0x%x\t0x%08x\t%s\t%s' % r[:5] + ('\t@0x%x+0x%x' % (r[5], r[2] - r[5]) if r[3] == 'MID' else ''))
print('# totals', tot, file=sys.stderr)
