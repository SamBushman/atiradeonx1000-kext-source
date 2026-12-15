#!/usr/bin/env python3
"""proof_imgdiff.py - per-function difference between two rebuilt images of the same corpus (head vs a pending fix image), fork H, Dec 15.
  proof_imgdiff.py --a HEAD_IMG --a-nm HEAD.nm --b FIX_IMG --b-nm FIX.nm --out FILE
Same normalisation as proof_static.py (direct branches resolved by callee name+offset in each image's own function table; every other word must be bit-equal).
Output: name addr_a size_a addr_b size_b class [IDENT | DIFF | DIFF-LEN | ONLY-A | ONLY-B | IDENT-DATAREF]. IDENT-DATAREF = instruction words equal but the function forms a data address;
that is only 'unchanged' if the data symbols it can reach have the same addresses in both images (the script also prints the number of data symbols whose address differs)."""
import argparse, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import proof_static as ps

def funcs_from_nm(path, img):
    syms = ps.load_nm(path)
    lo = img.text[0]['addr']; hi = lo + img.text[0]['size']
    tx = [(a, n) for a, t, n in syms if t in ('t', 'T', 'S', 's') and lo <= a < hi]
    tx.sort(); out = []
    seen = set()
    for i, (a, n) in enumerate(tx):
        if a in seen: continue
        seen.add(a)
        nxt = next((b for b, _ in tx[i + 1:] if b > a), hi)
        out.append((a, nxt, n))
    return out, syms

def main():
    ap = argparse.ArgumentParser()
    for k in ('a', 'a-nm', 'b', 'b-nm', 'out'): ap.add_argument('--' + k, required=True)
    a = ap.parse_args()
    A = ps.Img(a.a); B = ps.Img(a.b)
    fa, sa = funcs_from_nm(a.a_nm, A); fb, sb = funcs_from_nm(a.b_nm, B)
    A.set_funcs(fa); B.set_funcs(fb)
    da = {n: (s, e) for s, e, n in fa}; db = {n: (s, e) for s, e, n in fb}
    ndata = sum(1 for (x, t, n) in sa if t in ('d', 'D', 'b', 'B') for y in [x] if n in {m for _, tt, m in sb if tt in ('d', 'D', 'b', 'B')} and dict((m, z) for z, tt, m in sb).get(n) != x)
    out = []
    for n in sorted(set(da) | set(db)):
        if n not in db: out.append((n, hex(da[n][0]), da[n][1] - da[n][0], '-', '-', 'ONLY-A')); continue
        if n not in da: out.append((n, '-', '-', hex(db[n][0]), db[n][1] - db[n][0], 'ONLY-B')); continue
        (s1, e1), (s2, e2) = da[n], db[n]
        w1 = ps.strip_nops(A.words(s1, e1 - s1) or ()); w2 = ps.strip_nops(B.words(s2, e2 - s2) or ())
        if len(w1) != len(w2): cls = 'DIFF-LEN'
        else:
            k1 = ps.norm(w1, s1, A); k2 = ps.norm(w2, s2, B)
            cls = 'IDENT' if k1 == k2 else 'DIFF'
            if cls == 'DIFF':
                shift = (s1 - s2) & 0xffff; ok = True; nd = 0
                for x, y in zip(k1, k2):
                    if x == y: continue
                    nd += 1
                    if isinstance(x, int) and isinstance(y, int) and (x >> 16) == (y >> 16) and ((x - y) & 0xffff) == shift: continue
                    ok = False; break
                if ok and nd: cls = 'PIC-SHIFT'
            if cls == 'IDENT' and ps.refs_data(w1): cls = 'IDENT-DATAREF'
        out.append((n, hex(s1), len(w1) * 4, hex(s2), len(w2) * 4, cls))
    with open(a.out, 'w') as o:
        o.write('#name\taddr_a\tsize_a\taddr_b\tsize_b\tclass\n')
        for r in out: o.write('\t'.join(map(str, r)) + '\n')
    import collections
    print(collections.Counter(r[5] for r in out), 'data symbols with a different address:', ndata)

if __name__ == '__main__': main()
