#!/usr/bin/env python3
"""missing_fn_pair.py STOCK HEAD STATIC_TSV NOHEAD_TSV OUT.tsv - find the head-side code of stock functions that have no head SYMBOL.
Finding (Dec 18): the head image holds them as ANONYMOUS code: the head corpus names a function only for the Ghidra rows it transcribed, and the stock functions without a head symbol sit in head
text ranges that no mapped row's [head_addr, head_addr+head_size) covers (e.g. stock LoopHeader::getKindName 0xe77c0 = head 0xf9760 inside the range of Block__isSimple's symbol).
Method: (1) head text minus every mapped row's extent = unaccounted head intervals; (2) each interval is carved into code pieces (split after blr/bctr/unconditional b when no forward branch of the piece
reaches beyond, and at nop padding); (3) every stock NO-HEAD function is paired with the pieces of the head interval between the head addresses of its nearest mapped stock neighbours (ledger order is address
order in both images for 93 % of mapped rows), by order and size ratio; (4) for the stock functions pointed at by a vtable word: the stock vtable (words around it that are mapped functions) is located
in the head data by the head addresses of the neighbours, and the head slot's target is read.  Output = candidates only: the PROOF is the run in isolation (stock vs head on the same inputs)."""
import sys, os, re, struct, bisect, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil
from capstone import Cs, CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN
simg, himg, stp, nhp, out = sys.argv[1:6]
S = machoutil.load(simg); H = machoutil.load(himg)
md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
rows = [l.rstrip('\n').split('\t') for l in open(stp) if not l.startswith('#')]
R = sorted((int(r[2], 16), r[1], int(r[3]), int(r[4], 16), int(r[5]), r[7]) for r in rows)   # stock addr, name, ssize, head addr, hsize, class
mapped = [(a, n, h, hs) for a, n, s, h, hs, c in R if h]
ma = [m[0] for m in mapped]
ht = [s for s in H.secs if s['name'] == '__text'][0]; hlo, hhi = ht['addr'], ht['addr'] + ht['size']
cov = sorted((h, h + hs) for a, n, h, hs in mapped if hs)
def carve(a, b):
    code = H.read(a, b - a); ins = list(md.disasm(code, a)); pieces = []; start = None; reach = 0
    for i in ins:
        if i.mnemonic == 'nop' and start is None: continue
        if start is None: start = i.address; reach = 0
        o = i.op_str
        if i.mnemonic[0] == 'b' and o and '0x' in o.split(',')[-1] and i.mnemonic not in ('bctr', 'bctrl', 'blr', 'blrl', 'bl'):
            try: reach = max(reach, int(o.split(',')[-1].strip(), 16))
            except ValueError: pass
        end = i.mnemonic in ('blr', 'bctr') or (i.mnemonic == 'b' and not o.startswith('0x1') and False)
        if i.mnemonic == 'b' and i.address >= reach: end = True
        if end and i.address + 4 > reach - 0 and i.address >= reach - 4 + 0 or (end and i.address >= reach):
            pieces.append((start, i.address + 4 - start)); start = None
    if start is not None: pieces.append((start, b - start))
    return pieces
# unaccounted intervals
iv = []; pos = hlo
for lo, hi in cov:
    if lo > pos: iv.append((pos, lo))
    pos = max(pos, hi)
if pos < hhi: iv.append((pos, hhi))
pieces = []
for a, b in iv:
    if b - a >= 8: pieces += carve(a, b)
pa = [p[0] for p in pieces]
# stock vtable words -> function
sdata = [s for s in S.secs if s['seg'] == '__DATA' and (s['flags'] & 0xff) not in (1, 0xc) and s['size']]
hdata = [s for s in H.secs if s['seg'] == '__DATA' and (s['flags'] & 0xff) not in (1, 0xc) and s['size']]
def words(M, secs):
    w = {}
    for s in secs:
        d = M.read(s['addr'], s['size'])
        for i in range(0, len(d) - 3, 4): w[s['addr'] + i] = struct.unpack('>I', d[i:i + 4])[0]
    return w
sw = words(S, sdata); hw = words(H, hdata)
sref = collections.defaultdict(list)
for a, v in sw.items(): sref[v].append(a)
s2h = {m[0]: m[2] for m in mapped}
hword_by_val = collections.defaultdict(list)
for a, v in hw.items(): hword_by_val[v].append(a)
groups = collections.OrderedDict(); items = []
for l in open(nhp):
    q = l.rstrip('\n').split('\t')
    if q[0] != 'GLDriver' or 'NO-SYMBOL' not in q[4] or re.search(r'atexit|keymgr|stub|routines|globals|add_routine|lookup', q[1]): continue
    items.append((int(q[2], 16), q[1], int(q[3])))
for a, n, sz in sorted(items):
    i = bisect.bisect_left(ma, a); groups.setdefault(i, []).append((a, n, sz))
res = []
for i, grp in groups.items():
    plo = mapped[i - 1][2] if i else hlo; phi = mapped[i][2] if i < len(mapped) else hhi
    pcs = carve(plo, phi) if phi > plo and phi - plo < 0x20000 else []
    first_n = pcs[1:] if pcs else []
    conf = 'COUNT-MATCH' if len(first_n) == len(grp) else 'COUNT-MISMATCH(%d pieces after the neighbour, %d stock functions)' % (len(first_n), len(grp))
    for k, (a, n, size) in enumerate(grp):
        best = first_n[k] if len(first_n) == len(grp) else min(first_n, key=lambda pc: abs(pc[1] - size)) if first_n else None
        vt = ''
        for w in sref.get(a, []):
            anchors = []
            for kk in range(-6, 7):
                if kk and (w + 4 * kk) in sw and sw[w + 4 * kk] in s2h: anchors.append((kk, s2h[sw[w + 4 * kk]]))
            hit = None
            for kk, h in anchors:
                for ha in hword_by_val.get(h, []):
                    tgt = ha - 4 * kk
                    if all(hw.get(tgt + 4 * k2) == h2 for k2, h2 in anchors if (tgt + 4 * k2) in hw): hit = tgt; break
                if hit: break
            vt += ('stock slot %x -> head slot %x = %x;' % (w, hit, hw[hit])) if hit and hit in hw else 'stock slot %x: head vtable not located (anchors %d);' % (w, len(anchors))
        res.append((n, '0x%x' % a, size, '%x..%x' % (plo, phi), ('%x+%d' % best) if best else '-', conf, vt))
with open(out, 'w') as o:
    o.write('#function\tstock_addr\tstock_size\thead_neighbour_interval\thead_piece(addr+size)\tpairing\tvtable\n')
    for r in res: o.write('\t'.join(map(str, r)) + '\n')
print(len(groups), 'neighbour groups,', len(res), 'stock functions;', sum(1 for r in res if r[5] == 'COUNT-MATCH'), 'in COUNT-MATCH groups')
