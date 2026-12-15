#!/usr/bin/env python3
"""proof_static.py - static tier of the per-function proof ledger: stock code vs rebuilt (head) code.

  proof_static.py --corpus NAME --ledger Userspace/<C>/ppc/ledger.tsv --stock STOCK_MACHO --head HEAD_MACHO --nm HEAD.nm [--out FILE]

For every function of the corpus ledger (stock address, size, name) it finds the same-named function in the rebuilt image (HEAD.nm = `nm -n` of the
rebuilt image) and compares the two instruction streams word by word. The ONLY normalisation is for direct branches (b, bl, bc, bcl): the branch
displacement is replaced by what it points at, i.e. (a) inside the function: the instruction index of the target, (b) outside: (callee name, offset into
that callee) resolved through each image's own function table, or the import name for a symbol stub. A target that cannot be resolved by name makes the
function DIFF (never IDENT). Trailing alignment nops are dropped. Every other word (register fields, immediates, data displacements, jump tables)
must be bit-equal. IDENT therefore means: same instruction sequence, same registers, same immediates, same control flow, same callees - the strongest
static statement this tool can make, and it is sound (it can only miss equivalences, never invent one). Rebuilt images that moved data differ in every
PIC address word, so most data-touching functions are DIFF here and need the semantic tier or a differential run.

Output columns: corpus function stock_addr stock_size head_addr head_size shape static_class ndiff first_diff_index note
  shape = leaf | loops | calls | loops+calls (from the STOCK words: a backward direct branch inside the function = loop; bl/bcl/blrl/bctrl = call)
  static_class = IDENT | IDENT-DATAREF | DIFF | DIFF-LEN | NO-HEAD | NO-STOCK-BYTES | DUP-HEAD
  IDENT-DATAREF = instruction words equal but the function forms a PIC/absolute address (data layout moved): NOT closed
"""
import argparse, os, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil  # noqa: E402

NOP = 0x60000000


def sx(v, bits):
    return v - (1 << bits) if v & (1 << (bits - 1)) else v


def decode_branch(w, pc):
    """-> (kind, target, link) for direct branches, else None. kind 'b' (I-form) or 'bc' (B-form)."""
    op = w >> 26
    if op == 18:
        li = sx(w & 0x03fffffc, 26)
        aa = (w >> 1) & 1
        return ('b', (li if aa else (pc + li)) & 0xffffffff, w & 1)
    if op == 16:
        bd = sx(w & 0xfffc, 16)
        aa = (w >> 1) & 1
        return ('bc', (bd if aa else (pc + bd)) & 0xffffffff, w & 1)
    return None


def is_indirect_call(w):
    op = w >> 26
    if op != 19:
        return False
    xo = (w >> 1) & 0x3ff
    return xo in (16, 528) and (w & 1) == 1   # bclrl / bcctrl


def load_nm(path):
    """-> sorted list of (addr, type, name) text-ish symbols"""
    out = []
    for ln in open(path, errors='replace'):
        p = ln.split()
        if len(p) == 3 and p[1] in ('t', 'T', 'S', 's', 'd', 'D', 'b', 'B', 'a', 'A'):
            try:
                out.append((int(p[0], 16), p[1], p[2]))
            except ValueError:
                pass
    out.sort()
    return out


def stub_map(m):
    """addr of every symbol stub -> import name (via the indirect symbol table)"""
    res = {}
    for s in m.secs:
        t = s['flags'] & 0xff
        if t == 8 and s['r2']:                       # S_SYMBOL_STUBS
            n = s['size'] // s['r2']
            for i in range(n):
                idx = s['r1'] + i
                if idx < len(m.indirect):
                    si = m.indirect[idx]
                    if si < len(m.syms):
                        res[s['addr'] + i * s['r2']] = 'stub:' + m.syms[si]['name']
    return res


class Img:
    def __init__(self, path):
        self.m = machoutil.load(path)
        self.stubs = stub_map(self.m)
        self.text = [s for s in self.m.secs if s['name'] == '__text']
        self.funcs = []     # sorted [(start, end, name)]

    def words(self, addr, n):
        b = self.m.read(addr, n)
        if b is None or len(b) < n:
            return None
        return struct.unpack('>%dI' % (n // 4), b[: n - (n % 4)])

    def set_funcs(self, funcs):
        self.funcs = sorted(funcs)
        self._starts = [f[0] for f in self.funcs]

    def resolve(self, addr):
        if addr in self.stubs:
            return (self.stubs[addr], 0)
        import bisect
        i = bisect.bisect_right(self._starts, addr) - 1
        if i >= 0:
            s, e, nm = self.funcs[i]
            if s <= addr < e:
                return (nm, addr - s)
        return None


def refs_data(ws):
    """True when the words build an address that may name image data: a PIC base setup (bcl 20,31,$+4) or any lis/addis (absolute high half).
    Identical words in such a function do NOT show that both images read the same object (the data layout moved), so it can never be IDENT."""
    for w in ws:
        if (w & 0xffff0003) == 0x429f0001:
            return True
        if (w >> 26) == 15:
            return True
    return False


def strip_nops(ws):
    ws = list(ws)
    while ws and ws[-1] == NOP:
        ws.pop()
    return ws


def norm(ws, start, img):
    """normalised key list for a function body"""
    out = []
    end = start + 4 * len(ws)
    for i, w in enumerate(ws):
        pc = start + 4 * i
        br = decode_branch(w, pc)
        if br is None:
            out.append(w)
            continue
        kind, tgt, lk = br
        if start <= tgt < end and not lk:
            out.append((kind, 'in', (tgt - start) // 4, w & 0xffff0003 if kind == 'bc' else w & 0xfc000003))
            continue
        r = img.resolve(tgt)
        if r is None:
            out.append(('unresolved', tgt, i))   # never equal to the other side's key
            continue
        out.append((kind, r[0], r[1], w & 0xffff0003 if kind == 'bc' else w & 0xfc000003))
    return out


def shape_of(ws, start):
    end = start + 4 * len(ws)
    calls = loops = False
    for i, w in enumerate(ws):
        pc = start + 4 * i
        if is_indirect_call(w):
            calls = True
        br = decode_branch(w, pc)
        if br:
            kind, tgt, lk = br
            if lk:
                calls = True
            elif start <= tgt <= pc and end > tgt:
                loops = True
    return ('loops+calls' if loops and calls else 'loops' if loops else 'calls' if calls else 'leaf')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--corpus', required=True)
    ap.add_argument('--ledger', required=True)
    ap.add_argument('--stock', required=True)
    ap.add_argument('--head', required=True)
    ap.add_argument('--nm', required=True)
    ap.add_argument('--out')
    a = ap.parse_args()

    rows = []
    for ln in open(a.ledger):
        p = ln.rstrip('\n').split('\t')
        if len(p) >= 3:
            rows.append((int(p[0], 16), int(p[1]), p[2]))
    stock, head = Img(a.stock), Img(a.head)
    nm = load_nm(a.nm)
    htext = head.text[0]
    hlo, hhi = htext['addr'], htext['addr'] + htext['size']
    # head function table: text symbols; size = distance to the next symbol of any kind inside __text
    addrs = sorted({x[0] for x in nm if hlo <= x[0] < hhi})
    nxt = {addrs[i]: (addrs[i + 1] if i + 1 < len(addrs) else hhi) for i in range(len(addrs))}
    hfun, seen, dup = {}, {}, set()
    for ad, ty, name in nm:
        if ty in ('t', 'T') and hlo <= ad < hhi:
            if name in hfun and hfun[name] != ad:
                dup.add(name)
            hfun.setdefault(name, ad)
    head.set_funcs([(ad, nxt[ad], name) for name, ad in hfun.items()])
    stock.set_funcs([(ad, ad + sz, name) for ad, sz, name in rows])

    out = open(a.out, 'w') if a.out else sys.stdout
    out.write('#corpus\tfunction\tstock_addr\tstock_size\thead_addr\thead_size\tshape\tstatic_class\tndiff\tfirst_diff\n')
    cnt = {}
    for ad, sz, name in rows:
        sw = stock.words(ad, sz)
        if sw is None:
            cls, hs, had, shp, nd, fd = 'NO-STOCK-BYTES', 0, 0, '-', 0, -1
        else:
            sws = strip_nops(sw)
            shp = shape_of(sws, ad)
            if name in dup:
                cls, hs, had, nd, fd = 'DUP-HEAD', 0, 0, 0, -1
            elif name not in hfun:
                cls, hs, had, nd, fd = 'NO-HEAD', 0, 0, 0, -1
            else:
                had = hfun[name]
                hs = nxt[had] - had
                hw = head.words(had, hs)
                if hw is None:
                    cls, nd, fd = 'NO-HEAD', 0, -1
                else:
                    hws = strip_nops(hw)
                    if len(hws) != len(sws):
                        cls, nd, fd = 'DIFF-LEN', abs(len(hws) - len(sws)), -1
                    else:
                        ka, kb = norm(sws, ad, stock), norm(hws, had, head)
                        diffs = [i for i, (x, y) in enumerate(zip(ka, kb)) if x != y or (isinstance(x, tuple) and x[0] == 'unresolved')]
                        cls = ('IDENT-DATAREF' if refs_data(sws) else 'IDENT') if not diffs else 'DIFF'
                        nd, fd = len(diffs), (diffs[0] if diffs else -1)
        cnt[cls] = cnt.get(cls, 0) + 1
        out.write('%s\t%s\t0x%x\t%d\t0x%x\t%d\t%s\t%s\t%d\t%d\n' % (a.corpus, name, ad, sz, had, hs, shp, cls, nd, fd))
    sys.stderr.write('%s: %d functions %s\n' % (a.corpus, len(rows), ' '.join('%s=%d' % kv for kv in sorted(cnt.items()))))


if __name__ == '__main__':
    main()
