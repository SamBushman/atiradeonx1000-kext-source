"""graph-spec machinery of cov3.c (load_graphspec / gb_build / apply_graph), Python port for emurun.py. Supported directives (anything else raises Unsupported -> row UNSUPPORTED):
 type NAME SIZE [share]; fields: ptr u8 u16 u32 rand set pick randfill bits self padd fn fnd fnrec fnrecv fnrecw fnrecp fnrec1 fnrec3 fnrec3a fnreca list;
 func NAME ; arg N ptr|int|pick|rand|null (alternatives = several `func` blocks of one name)."""
import re
class Unsupported(Exception): pass
class PoolExhausted(Unsupported): pass
def _ty(s, n):
    # native fnfuzz_cov: gfind_type() on an undefined type prints 'graphspec: no type' and exit(2) in the child => native st=99
    if n not in s.types: raise PoolExhausted('no type ' + n)
    return s.types[n]
HOST = {}   # keyword -> host-callback name (the emulator maps a name to a trampoline address)
KW = {'fn': 'gs_nop', 'fnd': 'gs_nopd', 'fnrec': 'gs_rec', 'fnrecv': 'gs_recv', 'fnrecw': 'gs_recw', 'fnrecp': 'gs_recp', 'fnrec1': 'gs_rec1', 'fnrec3': 'gs_rec3', 'fnrec3a': 'gs_rec3a', 'fnreca': 'gs_reca'}
HOSTADDR = {}   # name -> trampoline address (filled by emurun)
def num(s):
    if s in KW: return ('host', KW[s])
    if s == 'fnout3': raise Unsupported('fnout3')
    return int(s, 0) & 0xffffffff
def val(x):
    return HOSTADDR[x[1]] if isinstance(x, tuple) else x
class Type:
    def __init__(s, name, size, share): s.name = name; s.size = size; s.share = share; s.f = []; s.inst = 0
class GSpec:
    def __init__(s, path):
        s.types = {}; s.funcs = []; ct = None; cf = None; s.unsup = set()
        for line in open(path):
            line = line.split('#')[0]; tok = line.split()
            if not tok: continue
            t0 = tok[0]
            if t0 == 'type' and len(tok) >= 3:
                ct = Type(tok[1], int(tok[2], 0), len(tok) >= 4 and tok[3] == 'share'); s.types[tok[1]] = ct; continue
            if t0 in ('ret', 'retpick', 'out', 'gcopy', 'gptr', 'gset', 'gwatch', 'env', 'scandirout', 'retcfstr'): s.unsup.add(t0); ct = None; continue
            if t0 == 'func' and len(tok) >= 2: cf = {'name': tok[1], 'args': []}; s.funcs.append(cf); ct = None; continue
            if cf is not None and t0 == 'arg' and len(tok) >= 3:
                n = int(tok[1]); k = tok[2]; a = {'n': n, 'pct': 100}
                if k == 'ptr' and len(tok) >= 4: a['kind'] = 'ptr'; a['t'] = tok[3]; a['pct'] = int(tok[4]) if len(tok) >= 5 else 100
                elif k == 'int' and len(tok) >= 5: a['kind'] = 'int'; a['a'] = num(tok[3]); a['b'] = num(tok[4])
                elif k == 'pick': a['kind'] = 'pick'; a['v'] = [num(x) for x in tok[3:67]]
                elif k == 'rand': a['kind'] = 'rand'
                elif k == 'null': a['kind'] = 'null'
                else: s.unsup.add('arg ' + k); a['kind'] = 'unsup'
                cf['args'].append(a); continue
            if ct is not None and len(tok) >= 2:
                off = num(tok[1]); g = {'k': t0, 'off': off, 'a': 0, 'b': 0, 'c': 100, 'v': []}
                if t0 == 'ptr' and len(tok) >= 3:
                    g['t'] = tok[2]
                    if len(tok) >= 4: g['c'] = num(tok[3])
                    if len(tok) >= 5: g['a'] = num(tok[4])
                elif t0 in ('u8', 'u16', 'u32') and len(tok) >= 4: g['a'] = num(tok[2]); g['b'] = num(tok[3])
                elif t0 == 'rand': pass
                elif t0 == 'set' and len(tok) >= 3: g['a'] = num(tok[2])
                elif t0 == 'pick': g['v'] = [num(x) for x in tok[2:10]]
                elif t0 == 'randfill' and len(tok) >= 3: g['a'] = num(tok[2]); g['b'] = num(tok[3]) if len(tok) >= 4 else 4096
                elif t0 == 'bits' and len(tok) >= 3: g['a'] = num(tok[2])
                elif t0 == 'self' and len(tok) >= 3: g['a'] = num(tok[2])
                elif t0 == 'fnq' and len(tok) >= 4: g['c'] = num(tok[2]); g['v'] = [num(x) for x in tok[3:11]]
                elif t0 == 'fnqp' and len(tok) >= 4: g['c'] = num(tok[2]); g['t'] = tok[3]; g['a'] = num(tok[4]) if len(tok) >= 5 else 100
                elif t0 == 'objfill' and len(tok) >= 3: g['a'] = num(tok[2])
                elif t0 in KW: pass
                else: s.unsup.add(t0); g['k'] = 'unsup'
                ct.f.append(g)
    def apply(s, name, R, ia, sa, w, base, size, qv=None):
        """mirror apply_graph for the func blocks of `name`; mutates ia/sa and the arena word list w. returns True when the function has a spec"""
        alts = [f for f in s.funcs if f['name'] == name]
        if not alts: return False
        if s.unsup:
            used = False
            for f in alts:
                for a in f['args']:
                    if a['kind'] == 'unsup': used = True
            # global directives (ret/out/g*...) apply to every function or by name: refuse rather than guess
            if s.unsup - {'arg unsup'} or used: raise Unsupported(','.join(sorted(s.unsup)))
        f = alts[R.r32() % len(alts)] if len(alts) > 1 else alts[0]
        for t in s.types.values(): t.inst = 0
        st = {'next': base + 0x1000}; lo_lim = base + size - 0xa000
        def rd(a): return w[(a - base) >> 2]
        def wr(a, v): w[(a - base) >> 2] = v & 0xffffffff
        def alloc(sz):
            a = st['next']; st['next'] += (sz + 15) & ~15
            if st['next'] > lo_lim: raise PoolExhausted('object pool exhausted')
            for o in range(0, sz, 4): wr(a + o, 0)
            if sz & 3:                       # partial last word: C memset zeroes only sz bytes
                pass
            return a
        def arena_ptr(): return base + 0x1000 + ((R.r32() % (size - 2 * 0x1000)) & ~3)
        def vt_ptr(): return 0x4f000000 + 4 * (R.r32() % 0x800)
        def obj_word():
            r = R.r32() % 100
            if r < 40: return arena_ptr()
            r = R.r32() % 6
            return 0 if r < 2 else (R.r32() % 16 if r < 5 else R.r32() % 4096)
        def grange(lo, hi): return lo if hi <= lo else lo + R.r32() % (hi - lo + 1)
        def build(t, depth):
            if t.share and t.inst: return t.inst
            a = alloc(t.size)
            if t.share: t.inst = a
            if depth > 6: return a
            for g in t.f:
                k = g['k']; off = a + val(g['off']) if not isinstance(g['off'], tuple) else None
                off = a + g['off']
                if k == 'ptr':
                    if R.r32() % 100 < g['c']: wr(off, build(_ty(s, g['t']), depth + 1) + g['a'])
                elif k == 'u8':
                    v = grange(g['a'], g['b']) & 0xff; wa = off & ~3; sh = 24 - 8 * (off & 3); wr(wa, (rd(wa) & ~(0xff << sh)) | (v << sh))
                elif k == 'u16':
                    v = grange(g['a'], g['b']) & 0xffff; wa = off & ~3; sh = 16 - 8 * (off & 2); wr(wa, (rd(wa) & ~(0xffff << sh)) | (v << sh))
                elif k == 'u32': wr(off, grange(g['a'], g['b']))
                elif k == 'rand': wr(off, R.r32())
                elif k == 'set': wr(off, val(g['a']))
                elif k == 'pick': wr(off, val(g['v'][R.r32() % len(g['v'])]))
                elif k == 'randfill':
                    for q in range(0, g['a'] - g['a'] % 4, 4): wr(off + q, R.r32() % g['b'])
                elif k == 'bits': wr(off, R.r32() & g['a'])
                elif k == 'self': wr(off, a + g['a'])
                elif k == 'fnq':
                    if g['c'] < 16: qv[g['c']] = val(g['v'][R.r32() % len(g['v'])]); wr(off, HOSTADDR['gs_q%d' % g['c']])
                elif k == 'fnqp':
                    if g['c'] < 16: qv[g['c']] = build(_ty(s, g['t']), depth + 1) if R.r32() % 100 < g['a'] else 0; wr(off, HOSTADDR['gs_q%d' % g['c']])
                elif k == 'objfill':
                    for q in range(0, g['a'] - g['a'] % 4, 4): wr(off + q, vt_ptr() if (q // 4) % 16 == 0 else obj_word())
                elif k in KW: wr(off, HOSTADDR[KW[k]])
                else: raise Unsupported(k)
            return a
        for a in f['args']:
            n = a['n']
            if n < 0 or n >= 16: continue
            kind = a['kind']
            if kind == 'unsup': raise Unsupported('arg')
            if kind == 'ptr': v = build(_ty(s, a['t']), 0) if R.r32() % 100 < a['pct'] else 0
            elif kind == 'int': v = grange(val(a['a']), val(a['b']))
            elif kind == 'pick': v = val(a['v'][R.r32() % len(a['v'])])
            elif kind == 'rand': v = R.r32()
            else: v = 0
            if n < 8: ia[n] = v & 0xffffffff
            else: sa[n - 8] = v & 0xffffffff
        return True
