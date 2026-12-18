#!/usr/bin/env python3
"""image_stream_diff.py IMG_A IMG_B OUT.tsv  - per-function instruction-stream comparison of two rebuilt images (same corpus, different source revision).
Functions = text symbols (name-matched).  Stream normalisation: bl/b targets outside the function -> callee SYMBOL name; in-function branches -> relative instruction offset; lis/addis immediates and the
displacement/immediate of the instruction that completes the address pair -> '*' (data layout moves when functions shrink); everything else (registers, stack offsets, frame size, small displacements) is kept.
Result per function: SAME, SIZE (instruction count differs), FRAME (the stwu frame size differs), STREAM (same length, instructions differ), ONLY-A / ONLY-B.  For STREAM/SIZE the first differing
instruction pair and the number of differing instructions are given, so the cause (dropped FPR param: fewer stfd/lfd/fmr; changed callee argument setup) can be read."""
import sys, os, re, collections, difflib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil
from capstone import Cs, CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN
md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
def load(p):
    m = machoutil.load(p); t = [s for s in m.secs if s['name'] == '__text'][0]
    syms = sorted((s['value'], s['name']) for s in m.syms if s['sect'] and t['addr'] <= s['value'] < t['addr'] + t['size'] and not s['name'].startswith('lbl_') and (s['type'] & 0xe) == 0xe)
    byaddr = {}
    for a, n in syms: byaddr.setdefault(a, n)
    ends = sorted(byaddr) + [t['addr'] + t['size']]
    fns = {}
    for i, a in enumerate(sorted(byaddr)):
        fns.setdefault(byaddr[a], (a, ends[i + 1]))
    return m, byaddr, fns
def norm(m, byaddr, a, b):
    ins = list(md.disasm(m.read(a, b - a), a)); out = []; pl = False
    for k, i in enumerate(ins):
        mn, o = i.mnemonic, i.op_str
        if mn in ('bl', 'b') and o.startswith('0x'):
            t = int(o, 16); out.append(('%s %s' % (mn, 'J%d' % ((t - a) // 4 - k) if a <= t < b else byaddr.get(t, 'T?'))) ); pl = False; continue
        if mn[0] == 'b' and o and '0x' in o.split(',')[-1] and mn not in ('bctr', 'bctrl', 'blr', 'blrl'):
            ps = o.split(','); t = int(ps[-1].strip(), 16); out.append('%s %s J%d' % (mn, ','.join(x.strip() for x in ps[:-1]), (t - a) // 4 - k)); pl = False; continue
        if mn in ('lis', 'addis'): out.append(mn + ' ' + o.split(',')[0]); pl = True; continue
        if pl and mn in ('addi', 'ori', 'lwz', 'stw', 'lfs', 'lfd', 'lbz', 'lhz', 'stb', 'sth', 'stfs', 'stfd'):
            out.append(mn + ' *'); pl = False; continue
        if mn == 'addi' and re.match(r'^r\d+,r2,', o.replace(' ', '')) and o.replace(' ','').split(',')[0] == 'r2': out.append('addi r2,r2,*'); continue   # PIC base scratch: the displacement into the data segment moves with the layout
        oo = o.replace(' ', '')
        def big(mt):   # data-segment displacements (|imm| >= 0x1000) move with the data layout; stack offsets and field offsets stay below
            v = int(mt.group(0), 0); return '*' if abs(v) >= 0x1000 else mt.group(0)
        oo = re.sub(r'-?0x[0-9a-f]+(?=\()|(?<=,)-?0x[0-9a-f]+$', big, oo) if mn in ('addi', 'lwz', 'lfd', 'lfs', 'stw', 'stfd', 'stfs', 'lbz', 'lhz', 'lha', 'stb', 'sth', 'ori', 'lwzu') else oo
        if mn in ('lfd', 'lfs') and not oo.endswith('(r1)') and '(' in oo: oo = re.sub(r'-?0x[0-9a-f]+\(', '*(', oo)   # constant-pool loads off the PIC/data base: the pool address moves with the layout
        pl = False; out.append(mn + ' ' + oo)
    return out
ma, ba, fa = load(sys.argv[1]); mb, bb, fb = load(sys.argv[2])
rows = []; cnt = collections.Counter()
for n in sorted(set(fa) | set(fb)):
    if n not in fb: rows.append((n, 'ONLY-A', 0, 0, 0, '')); cnt['ONLY-A'] += 1; continue
    if n not in fa: rows.append((n, 'ONLY-B', 0, 0, 0, '')); cnt['ONLY-B'] += 1; continue
    sa = norm(ma, ba, *fa[n]); sb = norm(mb, bb, *fb[n])
    if sa == sb: cnt['SAME'] += 1; continue
    fr = lambda s: next((x for x in s if x.startswith('stwu r1,')), '')
    cls = 'SIZE' if len(sa) != len(sb) else 'STREAM'
    if fr(sa) != fr(sb): cls = 'FRAME'
    sm = difflib.SequenceMatcher(None, sa, sb, autojunk=False); nd = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != 'equal')
    first = next(((sa[i1:i1 + 1], sb[j1:j1 + 1]) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != 'equal'), ((), ()))
    rows.append((n, cls, len(sa), len(sb), nd, '%s | %s' % (first[0][0] if first[0] else '-', first[1][0] if first[1] else '-'))); cnt[cls] += 1
with open(sys.argv[3], 'w') as f:
    f.write('#function\tclass\tinsns_A\tinsns_B\tdiff_insns\tfirst_diff(A | B)\n')
    for r in rows: f.write('\t'.join(map(str, r)) + '\n')
print(dict(cnt), 'functions A', len(fa), 'B', len(fb))
