#!/usr/bin/env python3
"""proof_cov.py - block coverage plumbing for fnfuzz_cov (one-shot breakpoints on the stock side).

  proof_cov.py blocks --ledger FNFUZZ_LEDGER.tsv --stock STOCK_MACHO --out blocks.tsv [--rows ID,ID..]
      static CFG of every ledger row's stock function: reachable basic-block leaders -> `ID<TAB>hex,hex,...` (the FNFUZZ_COVBLOCKS file) and blocks_meta.tsv (id name size nblocks flags).
      flags: INDIRECT (bctr/bcctr inside: jump-table targets are not recovered, so the function can never claim 100%), NOBYTES.
  proof_cov.py merge --ledger L --meta blocks_meta.tsv --blocks blocks.tsv --hits covout.txt --out coverage.tsv
      per row: blocks_total, blocks_hit, uncovered block addresses (hex list), flags.
Block = maximal straight-line run starting at a leader (entry, branch target, instruction after a branch). Only blocks reachable from the entry by static successors are counted."""
import argparse, collections, os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil
from proof_static import decode_branch


def switch_targets(words, start, pc):
    """targets of a PIC jump-table `bctr` (Darwin gcc): `cmplwi crN,rI,N; bgt default; ...; addis rT,rBase,hi; slwi; addi rT,rT,lo; lwzx rX,rA,rT; add rX,rX,rT; mtctr rX; bctr`
    with rBase = the pc-base register (`bl .+4` / `bdnzl .+4`; `mflr rBase`), table at base+hi*65536+lo holding 32-bit offsets relative to the table. Returns a list of addresses, or None."""
    end = start + 4 * len(words)
    def W(a): return words[(a - start) // 4]
    i = (pc - start) // 4
    if i < 3: return None
    if (W(pc - 4) >> 26) != 31 or ((W(pc - 4) >> 1) & 0x3ff) != 467: return None            # mtctr
    add_ = W(pc - 8)
    if (add_ >> 26) != 31 or ((add_ >> 1) & 0x1ff) != 266: return None                         # add rX,rX,rT
    rT = (add_ >> 11) & 31
    lo = hi = None; rB = None; N = None
    for k in range(3, 40):
        if i - k < 0: break
        w = W(pc - 4 * k); op = w >> 26
        if op == 14 and ((w >> 21) & 31) == rT and ((w >> 16) & 31) == rT and lo is None:       # addi rT,rT,lo
            lo = (w & 0xffff) - 0x10000 if w & 0x8000 else (w & 0xffff)
        elif op == 15 and ((w >> 21) & 31) == rT and lo is not None and hi is None:             # addis rT,rBase,hi
            rB = (w >> 16) & 31; hi = (w & 0xffff) - 0x10000 if w & 0x8000 else (w & 0xffff)
        elif op == 10 and N is None and hi is not None:                                         # cmplwi cr,rI,N
            N = w & 0xffff
        if hi is not None and N is not None: break
    if lo is None or hi is None or N is None or rB is None: return None
    base = None
    for j in range(0, i):
        w = W(start + 4 * j)
        if (w >> 26) == 31 and ((w >> 1) & 0x3ff) == 339 and ((w >> 21) & 31) == rB and j >= 1:   # mflr rB
            for q in range(1, 9):
                if j - q < 0: break
                b = W(start + 4 * (j - q))
                kind = decode_branch(b, start + 4 * (j - q))
                if kind and (b & 1) and kind[1] == start + 4 * (j - q) + 4:
                    base = start + 4 * (j - q) + 4
    if base is None: return None
    tbl = base + hi * 65536 + lo
    if N > 512: return None
    out = []
    for k in range(N + 1):
        a = tbl + 4 * k
        if not (start <= a < end): return None
        off = W(a); off = off - (1 << 32) if off & 0x80000000 else off
        t = (tbl + off) & 0xffffffff
        if not (start <= t < end) or t & 3: return None
        out.append(t)
    return out


def cfg(words, start, want_seen=False):
    n = len(words); end = start + 4 * n
    leaders = {start}; seen = set(); work = [start]; flags = set()
    while work:
        pc = work.pop()
        while start <= pc < end and pc not in seen:
            seen.add(pc)
            w = words[(pc - start) // 4]
            op = w >> 26
            if op in (16, 18):
                kind, tgt, lk = decode_branch(w, pc)
                if not lk and start <= tgt < end:
                    leaders.add(tgt); work.append(tgt)
                if op == 18 and not lk:
                    if pc + 4 < end: leaders.add(pc + 4)
                    break                       # unconditional: no fallthrough
                if pc + 4 < end: leaders.add(pc + 4)
                pc += 4; continue
            if op == 19:
                xo = (w >> 1) & 0x3ff
                if xo in (16, 528):
                    bo = (w >> 21) & 31
                    if xo == 528 and not (w & 1):
                        sw = switch_targets(words, start, pc)
                        if sw is None:
                            i_ = (pc - start) // 4
                            prev = words[i_ - 1] if i_ >= 1 else 0
                            prod = words[i_ - 2] if i_ >= 2 else 0
                            rX = (prev >> 21) & 31
                            is_mtctr = (prev >> 26) == 31 and ((prev >> 1) & 0x3ff) == 467
                            loaded = ((prod >> 26) == 32 and ((prod >> 21) & 31) == rX) or ((prod >> 26) == 31 and ((prod >> 1) & 0x3ff) == 23 and ((prod >> 21) & 31) == rX)
                            if is_mtctr and loaded:
                                flags.add('TAILCALL-PTR')        # `lwz rX,off(rA); mtctr rX; bctr`: a tail call through a code pointer loaded from memory: leaves the function
                                break
                            flags.add('INDIRECT'); break
                        flags.add('SWITCH')
                        for t in sw:
                            leaders.add(t); work.append(t)
                        break
                    # bcctrl / blrl: a call through a register; the callee returns here, so the block structure is unaffected: fall through
                    if xo == 16 and not (w & 1) and bo & 20 == 20:
                        break                   # blr
                    if pc + 4 < end: leaders.add(pc + 4)
                    pc += 4; continue
            pc += 4
    if want_seen:
        return sorted(l for l in leaders if l in seen), flags, seen
    return sorted(l for l in leaders if l in seen), flags


def unowned_chunk_leaders(img, own_lo, own_hi, seen, rows):
    """Dec 20 (coordinator): code reached from a row by an UNCONDITIONAL non-link branch (b) to a target in __text that lies outside the row's own extent and
    inside NO other ledger row's extent is CODE OF THAT ROW (nobody else owns it): it belongs to the row's true extent. rows = sorted [(addr, end)] of all
    ledger rows of the corpus (end = addr + gap to the next function start). Follows b chains transitively (a chunk may itself branch to another unowned chunk)
    and returns (leaders, chunks) where chunks = [(start, nwords)]. A target that is another row's ENTRY or lies inside another row's extent is not own code."""
    import bisect
    starts = [r[0] for r in rows]
    def owner(t):
        i = bisect.bisect_right(starts, t) - 1
        return i >= 0 and rows[i][0] <= t < rows[i][1] and not (own_lo <= t < own_hi)
    leaders = set(); chunks = []; done = set(); work = [(own_lo, own_hi, seen, img_words)] if False else []
    def scan(lo, hi, seen_set):
        out = []
        for pc in sorted(seen_set):
            w = struct.unpack('>I', img.read(pc, 4))[0]
            if (w >> 26) == 18 and not (w & 1):
                kind, tgt, lk = decode_branch(w, pc)
                if lk or lo <= tgt < hi or tgt in done: continue
                sec = img.sec_at(tgt)
                if not sec or sec['name'] != '__text': continue
                if owner(tgt): continue
                out.append(tgt)
        return out
    todo = scan(own_lo, own_hi, seen)
    while todo:
        t = todo.pop()
        if t in done: continue
        done.add(t)
        i = bisect.bisect_right(starts, t)
        end = rows[i][0] if i < len(rows) else t + 4096
        end = min(end, t + 4096)
        n = (end - t) // 4
        if n <= 0: continue
        ws = list(struct.unpack('>%dI' % n, img.read(t, n * 4)))
        L, fl, sn = cfg(ws, t, True)
        leaders |= set(L); chunks.append((t, len(sn)))
        todo += scan(t, t + 4 * n, sn)
    return sorted(leaders), chunks


def main():
    ap = argparse.ArgumentParser(); sp = ap.add_subparsers(dest='cmd')
    b = sp.add_parser('blocks'); b.add_argument('--ledger', required=True); b.add_argument('--stock', required=True); b.add_argument('--out', required=True); b.add_argument('--rows'); b.add_argument('--extent', help='extent_check.tsv: use the stock gap to the next function start as the extent (true extent = CFG-reachable blocks from the entry, not the ledger size)'); b.add_argument('--corpus')
    m = sp.add_parser('merge'); m.add_argument('--meta', required=True); m.add_argument('--blocks', required=True); m.add_argument('--hits', required=True); m.add_argument('--out', required=True)
    a = ap.parse_args()
    if a.cmd == 'blocks':
        gaps = {}; known = set()
        if a.extent:
            for l in open(a.extent):
                q = l.rstrip('\n').split('\t')
                if not l.startswith('#') and q[0] == a.corpus:
                    known.add(int(q[1], 16))
                    if q[5] in ('TRUNCATED', 'PAD'): gaps[int(q[1], 16)] = int(q[4])
        ROWS = sorted((int(q[1], 16), int(q[1], 16) + int(q[4])) for q in (l.rstrip('\n').split('\t') for l in open(a.extent)) if a.extent and not l.startswith('#') and len(q) >= 6 and q[0] == a.corpus) if a.extent else []
        img = machoutil.load(a.stock); want = set(a.rows.split(',')) if a.rows else None
        out = open(a.out, 'w'); meta = open(os.path.splitext(a.out)[0] + '_meta.tsv', 'w'); meta.write('#id\tname\tstock_addr\tsize\tnblocks\tflags\n')
        for ln in open(a.ledger):
            p = ln.rstrip('\n').split('\t')
            if ln.startswith('#') or len(p) < 5: continue
            if want and p[0] not in want: continue
            ad, sz = int(p[2], 16), int(p[4])
            if a.extent and ad not in known: sys.exit('proof_cov blocks: row %s (%s %x) has NO entry in %s: refusing the ledger-size fallback (Dec 16 audit); regenerate it with proof_extent.py --all-out' % (p[0], p[1], ad, a.extent))
            sz = max(sz, gaps.get(ad, 0))        # TRUE extent: walk the CFG over the whole gap; only blocks reachable from the entry become leaders
            raw = img.read(ad, sz)
            if raw is None or len(raw) < sz:
                meta.write('%s\t%s\t%x\t%d\t0\tNOBYTES\n' % (p[0], p[1], ad, sz)); continue
            ws = struct.unpack('>%dI' % (sz // 4), raw[:sz - sz % 4])
            while ws and ws[-1] == 0x60000000: ws = ws[:-1]
            L, fl, _sn = cfg(ws, ad, True)
            if a.extent:
                _ch, _chunks = unowned_chunk_leaders(img, ad, ad + 4 * len(ws), _sn, ROWS)
                if _ch: L = sorted(set(L) | set(_ch)); fl = set(fl) | {'TAILCHUNK'}
            out.write('%s\t%s\n' % (p[0], ','.join('%x' % x for x in L)))
            meta.write('%s\t%s\t%x\t%d\t%d\t%s\n' % (p[0], p[1], ad, sz, len(L), ','.join(sorted(fl)) or '-'))
    elif a.cmd == 'merge':
        blocks = {l.split('\t')[0]: l.rstrip('\n').split('\t')[1].split(',') for l in open(a.blocks)}
        hits = collections.defaultdict(set)
        for l in open(a.hits):
            q = l.split()
            if len(q) == 4: hits[q[0]].add(q[3])
        out = open(a.out, 'w'); out.write('#id\tname\tblocks_total\tblocks_hit\tuncovered\tflags\n')
        for l in open(a.meta):
            if l.startswith('#'): continue
            p = l.rstrip('\n').split('\t'); i = p[0]
            bl = blocks.get(i, []); h = hits.get(i, set())
            unc = [x for x in bl if x not in h]
            out.write('%s\t%s\t%d\t%d\t%s\t%s\n' % (i, p[1], len(bl), len(bl) - len(unc), ','.join(unc) or '-', p[5]))


if __name__ == '__main__':
    main()
