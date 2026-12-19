#!/usr/bin/env python3
# insert_unique<string,pair<string,TSymbol>> (stock glprog 97c30be0, ledger row LN004) graph specs (fork F, Dec 19). Calls real _M_insert (97c1e7c0), char_traits compare (97c1e7e0), _Rb_tree_decrement (97c1e7a0).
# tree object (arg1): +0 pool allocator (NCPOOL via gset SRD_a7b7ba1c &NCTD), +4 header; header +4 root, +8 leftmost, +0xc rightmost; node +0 color (1 = black, so rebalance never reads the parents), +4 parent, +8 left, +0xc right, +0x10 string {+0x14 data ptr = rep+0xc}; rep +0 len, +4 cap, +8 refc, +0xc text. value (arg2) = string at +0.. with data ptr at +4.
import sys
POOL = """type AEMAL 0x400
type NCPAGE 0x800
type NCPOOL 0x40 share
  set 0x4 0x800
  set 0xc 0x7
  set 0x14 0x10
  ptr 0x1c NCPAGE
type NCTD 0x10
  ptr 0x0 NCPOOL
"""
def rep(nm, t):
    b = t.encode().ljust(8, b'\0')
    return "type %s 0x40\n  set 0x0 %d\n  set 0x4 %d\n  set 0x8 0\n  set 0xc 0x%s\n  set 0x10 0x%s\n" % (nm, len(t), len(t), b[:4].hex(), b[4:8].hex())
def gen(name, doc, tree, val):
    """tree: dict key -> (text, left key|None, right key|None, parent key|None); root key 'R' or None; leftmost/rightmost computed"""
    s = "# insert_unique<string,pair<string,TSymbol>> (stock glprog 97c30be0) %s (fork F, Dec 19): %s\n" % (name, doc) + POOL
    s += rep('IVREP', val)
    s += "type IVTXT 0x10\n  ptr 0x4 IVREP 100 +0xc\n"
    keys = list(tree)
    def key_order(k, out):   # inorder
        if k is None: return
        key_order(tree[k][1], out); out.append(k); key_order(tree[k][2], out)
    ino = []; key_order('R' if tree else None, ino)
    for k in keys:
        t, l, r, p = tree[k]
        s += rep('IR' + k, t)
        s += "type IN%s 0x20 share\n  set 0x0 1\n" % k
        if p: s += "  ptr 0x4 IN%s\n" % p
        if l: s += "  ptr 0x8 IN%s\n" % l
        if r: s += "  ptr 0xc IN%s\n" % r
        s += "  ptr 0x14 IR%s 100 +0xc\n" % k
    s += "type IHDR 0x20 share\n"
    if tree:
        s += "  ptr 0x4 INR\n  ptr 0x8 IN%s\n  ptr 0xc IN%s\n" % (ino[0], ino[-1])
    else:
        s += "  ptr 0x8 IHDR\n  ptr 0xc IHDR\n"
    s += "type IVTREE 0x20\n  ptr 0x0 NCPOOL\n  ptr 0x4 IHDR\ntype IVRET 0x20\n"
    s += "func std___Rb_tree_std__string_std__pair_std__string_const_TSymbol___std___Select1st_std__pair_std__string_const_TSymbol____std__less_std__string__pool_allocator_std__pair_std__string_const_TSymbol______insert_unique\n  arg 0 ptr IVRET\n  arg 1 ptr IVTREE\n  arg 2 ptr IVTXT\n"
    s += "gset SRD_a7b7ba1c &NCTD\n"
    open('fr_iu_%s.spec' % name, 'w').write(s)
R = lambda t, l=None, r=None: {'R': (t, l, r, None)}
gen('a', 'empty tree, key a: insert as leftmost', {}, 'a')
gen('b', 'root m, key a (less): left null, root is leftmost -> insert', R('m'), 'a')
gen('c', 'root m, key z (greater): right null -> compare root<key -> insert', R('m'), 'z')
gen('d', 'root m, key m (equal): duplicate, not inserted', R('m'), 'm')
gen('e', 'root ab, key a: compare equal over min length, length differs (node longer): not less', R('ab'), 'a')
gen('f', 'root a, key ab: equal prefix, key longer -> node < key', R('a'), 'ab')
T3 = {'R': ('m', 'L', None, None), 'L': ('c', None, 'X', 'R'), 'X': ('f', None, None, 'L')}
gen('g', 'root m, left c, c.right f; key d: ends at f.left, not leftmost -> decrement -> c < d -> insert', T3, 'd')
gen('h', 'same tree, key c: decrement -> c == c not less -> duplicate', T3, 'c')
T2 = {'R': ('m', 'L', None, None), 'L': ('c', None, None, 'R')}
gen('i', 'root m, left c; key e: c.right null, c<e -> insert', T2, 'e')
gen('j', 'root m, left c; key a: c is leftmost -> insert', T2, 'a')
gen('k', 'root m, left c; key c: equal, duplicate', T2, 'c')
