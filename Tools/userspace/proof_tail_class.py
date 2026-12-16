#!/usr/bin/env python3
"""proof_tail_class.py - OFFLINE static classification of the uncovered blocks of closed-candidate rows (fork H, Dec 15).
  proof_tail_class.py --ledger Userspace/PROOF_LEDGER.tsv --corpus GLEngine --stock STOCK_MACHO --names FILE --out OUT.tsv
Reads uncovered block lists from the ledger notes ("uncovered: a,b,..."), and for each uncovered block finds the predecessor edge(s) in the stock CFG: the conditional branch that guards it and
the compare that feeds it, and classifies the guard by where the compared register came from (linear backward scan, crude, labelled as such):
  ARG-COMPARE    compare of a register that is an unmodified incoming argument (r3-r10) or of an immediate: a directed input (arg value) can reach it
  CALL-RESULT    compare of the value returned by the preceding call (bl ... ; cmp r3): error path needing a failing callee / import
  MEM-LOAD       compare of a value loaded from memory (state-dependent: struct field, global, table entry)
  BIT-TEST       rlwinm./andi. flag test on a register (flag bit of an argument or state word)
  LOOP-EXIT/BACK block reached only along a loop edge (needs iteration count)
  SWITCH-ARM     target of a jump-table dispatch
  FALLTHRU-ONLY  reached only by fall-through from a block that itself is uncovered (follows the real guard)
  UNKNOWN        none of the above
It never decides unreachability: DEAD is only reported when the block has NO predecessor edge at all in the CFG (cannot happen for CFG-reachable blocks), so every class here is a REACHABLE block. Static reachability is a CFG property, not a proof that a caller-valid state exists."""
import argparse, os, re, struct, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil
from proof_cov import cfg
from proof_static import decode_branch

def bi_name(bi): return 'cr%d.%s' % (bi >> 2, ('lt', 'gt', 'eq', 'un')[bi & 3])

def cmp_info(w):
    op = w >> 26
    if op in (10, 11): return ('cmpl' if op == 10 else 'cmp', 'imm', (w >> 16) & 31, w & 0xffff if op == 10 else (w & 0xffff) - (0x10000 if w & 0x8000 else 0), (w >> 23) & 7)
    if op == 31 and ((w >> 1) & 0x3ff) in (0, 32): return ('cmp' if ((w >> 1) & 0x3ff) == 0 else 'cmpl', 'reg', (w >> 16) & 31, (w >> 11) & 31, (w >> 23) & 7)
    if op == 63 and ((w >> 1) & 0x3ff) in (0, 32): return ('fcmp', 'reg', (w >> 16) & 31, (w >> 11) & 31, (w >> 23) & 7)
    if op == 28: return ('andi.', 'imm', (w >> 21) & 31, w & 0xffff, 0)      # andi. rA,rS,UI  (rS in bits 21-25)
    if op == 21 and (w & 1): return ('rlwinm.', 'imm', (w >> 21) & 31, 0, 0)
    return None

def origin(words, start, i, reg):
    """where does `reg` come from at instruction index i (linear scan back, <=40 instr)"""
    for k in range(i - 1, max(-1, i - 41), -1):
        w = words[k]; op = w >> 26
        if op in (16, 18, 19) and (w & 1) and op in (18, 16): return 'CALL-RESULT' if reg == 3 else 'AFTER-CALL'
        if op == 19 and (w & 1): return 'CALL-RESULT' if reg == 3 else 'AFTER-CALL'
        rt = None
        if op in (32, 34, 40, 42, 33, 35, 41, 43): rt = (w >> 21) & 31; kind = 'MEM-LOAD'
        elif op in (14, 15, 24, 25, 12, 13, 8, 7): rt = (w >> 21) & 31 if op in (14, 15, 8, 7) else (w >> 16) & 31; kind = 'ARG-COMPARE' if op in (14, 15) else 'COMPUTED'
        elif op in (21, 20, 23, 22): rt = (w >> 16) & 31; kind = 'BIT-TEST'
        elif op == 31:
            xo = (w >> 1) & 0x3ff
            if xo in (23, 87, 279, 343, 55, 119, 311, 375): rt = (w >> 21) & 31; kind = 'MEM-LOAD'
            else: rt = (w >> 21) & 31 if xo in (444, 28, 316, 124, 60, 26, 922, 954, 536, 824, 792, 24, 413) else (w >> 21) & 31; kind = 'COMPUTED'
        if rt is not None and rt == reg: return kind
    return 'ARG-COMPARE' if 3 <= reg <= 10 else 'UNKNOWN'

def classify(words, start, blk, leaders):
    n = len(words); end = start + 4 * n
    preds = []
    ls = sorted(leaders)
    for pc in range(start, end, 4):
        w = words[(pc - start) // 4]; op = w >> 26
        if op in (16, 18):
            kind, tgt, lk = decode_branch(w, pc)
            if not lk and tgt == blk: preds.append((pc, 'taken', w))
            if op == 16 and pc + 4 == blk: preds.append((pc, 'fall', w))
        elif pc + 4 == blk:
            if op == 19 and ((w >> 1) & 0x3ff) in (16, 528):
                if ((w >> 21) & 20) != 20 or (w & 1): preds.append((pc, 'fall', w))      # conditional blr/bctr (beqlr ...) or a call through lr/ctr falls through
            else: preds.append((pc, 'seq', w))
    if not preds: return 'DEAD-NO-PRED', ''
    res = []
    for pc, how, w in preds:
        op = w >> 26
        if how == 'seq': res.append(('FALLTHRU-ONLY', 'falls in from %x' % pc)); continue
        if op == 18: res.append(('UNCOND-JUMP', 'b from %x' % pc)); continue
        bo = (w >> 21) & 31; bi = (w >> 16) & 31
        if bo & 4 == 0 or (bo & 16) == 0 and bo & 4 == 0:   # counter-decrementing branch
            res.append(('LOOP-EXIT/BACK', 'bdnz/bdz at %x' % pc)); continue
        want_true = bool(bo & 8)
        taken = (how == 'taken')
        cond_val = want_true if taken else (not want_true)
        # find the compare writing the cr field
        crf = bi >> 2; ci = None
        i = (pc - start) // 4
        for k in range(i - 1, max(-1, i - 25), -1):
            c = cmp_info(words[k])
            if c and c[4] == crf: ci = (k, c); break
        if not ci: res.append(('UNKNOWN', 'no compare for %s before %x' % (bi_name(bi), pc))); continue
        k, c = ci
        src = origin(words, start, k, c[2])
        if c[0] in ('andi.', 'rlwinm.'): src = 'BIT-TEST'
        rel = ('<', '>', '==', 'unordered')[bi & 3]
        desc = '%s%s r%d %s %s -> block reached when (%s %s) is %s' % (c[0], '', c[2], 'vs imm' if c[1] == 'imm' else 'vs r', hex(c[3]) if c[1] == 'imm' else 'r%d' % c[3], 'r%d' % c[2], rel, 'TRUE' if cond_val else 'FALSE')
        res.append((src, desc))
    return res[0] if len(res) == 1 else (res[0][0], '; '.join(r[1] for r in res))

def main():
    ap = argparse.ArgumentParser()
    for k in ('ledger', 'corpus', 'stock', 'names', 'out', 'extent'): ap.add_argument('--' + k, required=(k != 'extent'))
    a = ap.parse_args()
    names = {l.strip() for l in open(a.names) if l.strip()}
    gaps = {}
    if a.extent:
        for l in open(a.extent):
            q = l.rstrip('\n').split('\t')
            if not l.startswith('#') and q[0] == a.corpus and q[5] in ('TRUNCATED', 'PAD'): gaps[int(q[1], 16)] = int(q[4])
    img = machoutil.load(a.stock); rows = []
    for l in open(a.ledger):
        p = l.rstrip('\n').split('\t')
        if p[0] != a.corpus or p[1] not in names: continue
        m = re.search(r'uncovered: ([0-9a-f,]+)', p[8]);
        if not m: continue
        rows.append((p[1], int(p[2], 16), int(p[3]), m[1].split(',')))
    out = open(a.out, 'w'); out.write('#corpus\tfunction\tblock\tclass\tdetail\n'); cnt = collections.Counter()
    for nm, ad, sz, unc in rows:
        sz = max(sz, gaps.get(ad, 0)); raw = img.read(ad, sz)
        if raw is None: continue
        ws = list(struct.unpack('>%dI' % (sz // 4), raw[:sz - sz % 4]))
        while ws and ws[-1] == 0x60000000: ws.pop()
        L, fl = cfg(ws, ad)
        for b in unc:
            bb = int(b, 16)
            if 'SWITCH' in fl and bb in L:
                pass
            c, d = classify(ws, ad, bb, L)
            if 'SWITCH' in fl and c in ('UNKNOWN', 'FALLTHRU-ONLY') and not any(True for _ in ()): c, d = 'SWITCH-ARM?', 'function has a jump table; block reached by dispatch or guard'
            cnt[c] += 1; out.write('%s\t%s\t%x\t%s\t%s\n' % (a.corpus, nm, bb, c, d))
    print(dict(cnt))
if __name__ == '__main__': main()
