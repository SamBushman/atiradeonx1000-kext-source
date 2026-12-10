# psn319.py STOCK REBUILT LEDGER SYMMAP NM : psnReportError with the debug sink installed, formats consuming 7..11 variadic words, stock vs rebuilt
import sys, os, struct
os.environ.setdefault('TD_GSET', 'DAT_001fa61c|psnSinkCallbacks_001fa61c=0x50006000,DAT_001fa618|psnSinkContext_001fa618=0x50007000')
sys.path.insert(0, os.path.expanduser('~/atiradeonx1000-kext-source/Tools/userspace/emu'))
import trace_diff as td
stock, reb, ledger, symmap, nm = sys.argv[1:6]
td._init(stock, reb, symmap, nm, ledger, nargs=os.path.expanduser("nargs.tsv"))
row = td.load_row(ledger, 'psnReportError')
(ssA, srA), (ssB, srB) = td._G['sims']['A'], td._G['sims']['B']
A = td.ARENA
FMTS = [
 "lookup(%s.%s, tex%02d)%s%s%s%s",                                              # 7 words (stock: 6 reg + 1 stack)
 "lookup_dxdy(%s.%s, r%02d.%s, r%02d.%s,  tex%02d)%s%s%s%s",                    # 11 words (6 reg + 5 stack)
 "+++ R300PSN_INST_HEADER : %08x %08x %02x %02x %04x %04x %04x %04x %04x %04x %04x\n",   # 11
 "+++ RGB_ADDR            : %04x %04x %04x %04x %02x %02x %02x\n",             # 7
 "+++ RGB_INST            : %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x\n",   # 11
 "plain %x %x\n",                                                               # 2 (control: both equal)
]
bad = 0; tot = 0
for fi, fmt in enumerate(FMTS):
    arena = bytearray(td.ARENA_SIZE)
    arena[0x4000:0x4000 + len(fmt) + 1] = fmt.encode() + b'\0'
    for k in range(6): s = ('str%d' % k).encode() + b'\0'; arena[0x5000 + 16 * k:0x5000 + 16 * k + len(s)] = s
    arena[0x6000:0x6004] = struct.pack('>I', td.CALLOUT + 16 * ssA.ids['vcb'])
    words = [0x1000000 + 0x111 * i for i in range(1, 12)]     # 11 distinct variadic words
    # string-typed words (%s) point at the arena strings
    ws = []; si = 0
    import re
    convs = re.findall(r'%[-+ #0]*\d*(?:\.\d+)?[a-zA-Z]', fmt)
    for i, c in enumerate(convs[:11]):
        if c.endswith('s'): ws.append(A + 0x5000 + 16 * (si % 6)); si += 1
        else: ws.append(0x1000 + 0x37 * (i + 1) + 0x10000 * (i + 1))
    ws += [0x77000000 + i for i in range(11 - len(ws))]
    ia = [0, A + 0x4000] + ws[:6]; sw = ws[6:11] + [0] * 11
    da = [0] * 13
    res = []
    for ss, sr, lab in ((ssA, srA, 'A'), (ssB, srB, 'B')):
        a = ss.run(row['stock'], ia, da, sw, bytes(arena)); b = sr.run(row['reb'], ia, da, sw, bytes(arena))
        v, det = td.compare(a, b, row['rc']); res.append((lab, v, det, a, b))
    for lab, v, det, a, b in res:
        tot += 1
        va = [e for e in a[1] if e[0] == 'C']
        print('fmt%d fill%s: %s  (%s/%s, %d/%d events)  %s' % (fi, lab, v, a[0], b[0], len(a[1]), len(b[1]), str(det)[:160]))
        if lab == 'A' and (len(sys.argv) > 6):
            for e in a[1]: print('   S', str(e)[:200])
            for e in b[1]: print('   R', str(e)[:200])
        if v != 'IDENTICAL': bad += 1
print('RESULT: %d/%d not IDENTICAL' % (bad, tot))
