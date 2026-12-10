# psn_dump.py STOCK REBUILT LEDGER SYMMAP NM [TRIALS] : psnDumpPixelShader with the debug sink installed (TD_GSET), random inputs; stock vs rebuilt, vsprintf va_list words compared
import sys, os, struct, collections
os.environ.setdefault('TD_GSET', 'DAT_001fa61c|psnSinkCallbacks_001fa61c=0x50006000,DAT_001fa618|psnSinkContext_001fa618=0x50007000')
os.environ.setdefault('TD_HEAP', '1'); os.environ.setdefault('TD_REPAIR', '12')
sys.path.insert(0, os.path.expanduser('~/atiradeonx1000-kext-source/Tools/userspace/emu'))
import trace_diff as td
stock, reb, ledger, symmap, nm = sys.argv[1:6]; N = int(sys.argv[6]) if len(sys.argv) > 6 else 300
td._init(stock, reb, symmap, nm, ledger, nargs=os.path.expanduser("nargs.tsv"))
row = td.load_row(ledger, 'psnDumpPixelShader')
(ssA, srA), (ssB, srB) = td._G['sims']['A'], td._G['sims']['B']
vcb = td.CALLOUT + 16 * ssA.ids['vcb']
cnt = collections.Counter(); wide = collections.Counter(); first = None
for t in range(N):
    g = td.Gen(row['id'] * 100003 + t); arena = bytearray(g.arena()); ia, da, sw = g.call(row['pc'], valid=(t % 2 == 1))
    arena[0x6000:0x6004] = struct.pack('>I', vcb)
    arena = td.prime_ring(bytes(arena), ia, row['pc'])
    a = ssA.run(row['stock'], ia, da, sw, arena); b = srA.run(row['reb'], ia, da, sw, arena)
    v, det = td.compare(a, b, row['rc'])
    nva = [len(e[2][2]) - 1 for e in a[1] if e[0] == 'C' and e[1] == 'vsprintf' and isinstance(e[2][2], tuple) and e[2][2][:1] == ('VA',)] if False else []
    ncall = sum(1 for e in a[1] if e[0] == 'C' and e[1] == 'vsprintf')
    wd = 0
    for e in a[1]:
        if e[0] == 'C' and e[1] == 'vsprintf':
            va = e[2][2]; va = getattr(va, 'raw', va)
            if isinstance(va, tuple) and va[:1] == ('VA',) and len(va) - 1 > 6: wd += 1
    if v == "READ_SET" and not globals().get("_rs"): globals()["_rs"] = 1; print("READ_SET trial", t, str(det)[:600])
    cnt[v] += 1; wide['trials_with_vsprintf'] += ncall > 0; wide['wide(>6 words) calls'] += wd; wide['trials_with_wide'] += wd > 0
    if v == 'EFFECTS' and first is None: first = (t, det)
print('verdicts', dict(cnt)); print(dict(wide))
if first: print('first EFFECTS trial %d: %s' % (first[0], str(first[1])[:300]))
