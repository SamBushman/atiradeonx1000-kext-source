#!/usr/bin/env python3
"""proof_patchgen.py - semi-automatic PATCHFILE generator for directed coverage (fork H, Dec 15).
For each uncovered block whose guard is `cmp(w)i R,imm` (or andi.) on a value R loaded by `lwz/lbz/lhz/lha R,off(r3)` (r3 = the ctx pointer 0x50001000 under FNFUZZ_LISTCTX), emit one FNFUZZ_PATCHFILE line
  function<TAB>*<TAB>0x50001000+off<TAB>value<TAB>width
with the value that makes the guarding branch take the edge into the block. One patch per (row, round): round k = k-th patchable uncovered block of the row (a patch applies to every trial of the function).
Blocks whose guard is not of this shape are listed as skipped with the reason (never guessed). Approximations (flagged in the output): r3 is assumed unmodified before the load (checked: load within the first 40 words and no write to r3 in the prefix for the common opcodes)."""
import argparse, os, re, struct, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil
from proof_cov import cfg
from proof_static import decode_branch
from proof_tail_class import cmp_info

CTX = 0x50001000
def writes_r3(w):
    op = w >> 26
    if op in (14, 15, 32, 34, 40, 42, 33, 35, 41, 43, 12, 13, 8, 24, 25, 26, 27, 28, 29, 20, 21, 23): 
        d = (w >> 21) & 31 if op in (14, 15, 32, 34, 40, 42, 33, 35, 41, 43, 8) else ((w >> 16) & 31 if op in (12, 13, 24, 25, 26, 27, 28, 29, 20, 21, 23) else (w >> 21) & 31)
        if op in (24, 25, 26, 27, 28, 29, 20, 21, 23, 12, 13): return d == 3
        return d == 3
    if op == 31:
        xo = (w >> 1) & 0x3ff
        if xo in (339, 444, 28, 316, 124, 60, 26, 922, 954, 536, 824, 792, 24, 413, 266, 40, 235, 104, 23, 87, 279, 343): return ((w >> 21) & 31) == 3 and xo not in (28, 316, 124, 60, 444, 26, 922, 954, 536, 824, 792, 24, 413) or ((w >> 16) & 31) == 3
        return False
    return False

def plan(words, start, blk):
    n = len(words); end = start + 4 * n; preds = []
    for pc in range(start, end, 4):
        w = words[(pc - start) // 4]; op = w >> 26
        if op == 16:
            kind, tgt, lk = decode_branch(w, pc)
            if not lk and tgt == blk: preds.append((pc, True, w))
            if pc + 4 == blk: preds.append((pc, False, w))
        elif op == 19 and ((w >> 1) & 0x3ff) == 16 and pc + 4 == blk and ((w >> 21) & 20) != 20 and not (w & 1): preds.append((pc, False, w))
    if len(preds) != 1: return None, 'not a single conditional predecessor (%d)' % len(preds)
    pc, taken, w = preds[0]; bo = (w >> 21) & 31; bi = (w >> 16) & 31
    if (bo & 4) == 0: return None, 'counter branch'
    cond = bool(bo & 8) if taken else (not bool(bo & 8))
    i = (pc - start) // 4; ci = None
    for k in range(i - 1, max(-1, i - 25), -1):
        c = cmp_info(words[k])
        if c and c[4] == (bi >> 2): ci = (k, c); break
    if not ci: return None, 'no compare'
    k, c = ci
    if c[0] not in ('cmp', 'cmpl', 'andi.') or c[1] != 'imm': return None, 'compare is %s/%s' % (c[0], c[1])
    R = c[2]; imm = c[3]; rel = bi & 3
    ld = None
    for j in range(k - 1, max(-1, k - 12), -1):
        w2 = words[j]
        if (w2 >> 26) in (32, 34, 40, 42) and ((w2 >> 21) & 31) == R:
            ld = (j, w2); break
        if (w2 >> 26) in (16, 18, 19) : return None, 'branch/call between load and compare'
    if not ld: return None, 'value of r%d not a plain load before compare' % R
    j, w2 = ld; op2 = w2 >> 26; ra = (w2 >> 16) & 31; off = w2 & 0xffff; off = off - 0x10000 if off & 0x8000 else off
    if ra != 3: return None, 'load base r%d (not the ctx r3)' % ra
    if j > 40 or any(writes_r3(words[q]) for q in range(0, j)): return None, 'r3 may be modified before the load'
    width = {32: 4, 34: 1, 40: 2, 42: 2}[op2]; mask = (1 << (8 * width)) - 1
    unsigned = c[0] in ('cmpl', 'andi.')
    if c[0] == 'andi.':
        v = 0 if cond else (imm & 0xffff)                       # (R & imm) == 0 is the eq TRUE case; our rel is eq
        if rel != 2: return None, 'andi. with non-eq'
        if cond is False: v = imm & mask or 1
        else: v = 0
    elif rel == 2: v = imm if cond else (imm + 1 if imm != -1 else 0)
    elif rel == 0: v = (imm - 1) if cond else imm
    elif rel == 1: v = (imm + 1) if cond else imm
    else: return None, 'unordered'
    if unsigned and v < 0: return None, 'unsigned value below 0'
    return (CTX + off, v & mask, width, 'load%d %s r3+%#x cmp %s %d rel %d want %s' % (width * 8, 'lwz' if op2 == 32 else 'l?', off & 0xffff, c[0], imm, rel, cond)), ''

def main():
    ap = argparse.ArgumentParser()
    for k in ('ledger', 'corpus', 'stock', 'names', 'outdir', 'tag', 'rows'): ap.add_argument('--' + k, required=True)
    ap.add_argument('--extent')
    a = ap.parse_args()
    names = {l.strip() for l in open(a.names) if l.strip()}
    gaps = {}
    if a.extent:
        for l in open(a.extent):
            q = l.rstrip('\n').split('\t')
            if not l.startswith('#') and q[0] == a.corpus and q[5] in ('TRUNCATED', 'PAD'): gaps[int(q[1], 16)] = int(q[4])
    img = machoutil.load(a.stock)
    rowsrc = {}
    for l in open(a.rows):
        p = l.rstrip('\n').split('\t')
        if not l.startswith('#') and len(p) > 4: rowsrc[p[1]] = l
    anchor = [l for l in open(a.rows) if l.startswith('#anchor')]
    os.makedirs(a.outdir, exist_ok=True)
    rounds = collections.defaultdict(list); skipped = collections.Counter(); plans = []
    for l in open(a.ledger):
        p = l.rstrip('\n').split('\t')
        if p[0] != a.corpus or p[1] not in names or p[1] not in rowsrc: continue
        m = re.search(r'uncovered: ([0-9a-f,]+)', p[8])
        if not m: continue
        ad, sz = int(p[2], 16), int(p[3]); sz = max(sz, gaps.get(ad, 0)); raw = img.read(ad, sz)
        ws = list(struct.unpack('>%dI' % (sz // 4), raw[:sz - sz % 4]))
        while ws and ws[-1] == 0x60000000: ws.pop()
        k = 0
        for b in m[1].split(','):
            r, why = plan(ws, ad, int(b, 16))
            if r is None: skipped[why.split(' (')[0]] += 1; plans.append((p[1], b, 'SKIP', why)); continue
            rounds[k].append((p[1], r)); plans.append((p[1], b, 'PATCH', '%#x=%#x w%d %s' % (r[0], r[1], r[2], r[3]))); k += 1
    for k, items in rounds.items():
        with open('%s/%s_r%d.patch' % (a.outdir, a.tag, k), 'w') as o:
            for nm, r in items: o.write('%s\t*\t%#x\t%x\t%d\n' % (nm, r[0], r[1], r[2]))
        sel = {nm for nm, _ in items}
        with open('%s/%s_r%d.tsv' % (a.outdir, a.tag, k), 'w') as o:
            o.writelines(anchor); o.writelines(rowsrc[n] for n in dict.fromkeys(nm for nm, _ in items))
    with open('%s/%s_plan.tsv' % (a.outdir, a.tag), 'w') as o:
        o.write('#function\tblock\tkind\tdetail\n'); o.writelines('\t'.join(x) + '\n' for x in plans)
    print({k: len(v) for k, v in rounds.items()}, dict(skipped))
if __name__ == '__main__': main()
