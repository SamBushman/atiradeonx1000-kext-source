#!/usr/bin/env python3
"""stock_ptr_reach.py CLASSIFY.tsv - the callee's reach through a pointer parameter, measured on the STOCK disassembly (#323 criterion 1).

For every row (corpus, callee, param) of frame_ptrarg_classify.py's output: find the callee in the stock image (address from the corpus header `/* name @ 0xADDR (N bytes) */`,
parameter index from the corpus signature -> register r3+index), then scan the callee linearly tracking which registers (and spilled r1 slots) hold `param + K`:
  load/store (lwz lbz lhz lha lfs lfd stw stb sth stfs stfd, update forms) through such a register: reach = max(reach, K + d + width)
  lmw/stmw: width 4*(32-rS);   lwzx/stwx/... through an aliased register: INDEXED (unbounded, reported)
  addi / mr / or: alias propagation;  any other write to a register drops its alias
  bl: to a function of the same corpus with an aliased argument register -> recurse with that parameter (reach added to K); to anything else (a stub: memcpy/memset/bcopy) with a constant
      length known in r5 (li/addi from r0) -> reach = K + length for r3/r4; unknown length -> UNKNOWN-CALL.  Volatile registers lose their alias after any call.
Branches are not followed (linear scan, aliases kept across them): a conservative upper bound for forward branches, a miss for pointer walks (a loop that advances the pointer: INDEXED/none).
Output: STOCKREACH<TAB>corpus<TAB>caller<TAB>local<TAB>size<TAB>callee<TAB>param<TAB>src_reach<TAB>stock_reach<TAB>verdict<TAB>notes
verdict: CONFIRMED (stock reach > size), BENIGN (stock reach <= size: the callee provably touches only the named scalar), UNBOUNDED / UNKNOWN (not provable)."""
import os, re, sys, struct, glob
here = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, here)
import machoutil, capstone
from capstone.ppc import *

TIGER = os.environ.get('TIGER', os.path.expanduser('~/Documents/ATI-X1900-Decomp/tiger-hd-pull'))
IMG = {'gld': 'ATIRadeonX1000GLDriver.bundle.bin', 'gleng': 'GLEngine.bundle.bin', 'glprog': 'libGLProgrammability.dylib', 'libgl': 'libGL.dylib', 'ga': 'ATIRadeonX1000GA.plugin.bin',
       'va': 'ATIRadeonX1000VADriver.bundle.bin'}
DIR = {'gld': 'ATIRadeonX1000GLDriver', 'gleng': 'GLEngine', 'glprog': 'libGLProgrammability', 'libgl': 'libGL', 'ga': 'ATIRadeonX1000GA', 'va': 'ATIRadeonX1000VADriver'}
LOAD = {'lwz': 4, 'lbz': 1, 'lhz': 2, 'lha': 2, 'lfs': 4, 'lfd': 8, 'stw': 4, 'stb': 1, 'sth': 2, 'stfs': 4, 'stfd': 8, 'lwzu': 4, 'lbzu': 1, 'lhzu': 2, 'stwu': 4, 'stbu': 1, 'sthu': 2, 'stfsu': 4, 'stfdu': 8}
STORE = {'stw', 'stb', 'sth', 'stfs', 'stfd', 'stwu', 'stbu', 'sthu', 'stfsu', 'stfdu'}
INDEXED = {'lwzx', 'lbzx', 'lhzx', 'lhax', 'lfsx', 'lfdx', 'stwx', 'stbx', 'sthx', 'stfsx', 'stfdx', 'lwzux', 'stwux', 'lwbrx', 'stwbrx', 'lvx', 'stvx', 'lwarx', 'stwcx.'}
md = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32 | capstone.CS_MODE_BIG_ENDIAN); md.detail = False
_img = {}; _funcs = {}


def image(c):
    if c not in _img: _img[c] = machoutil.load(os.path.join(TIGER, IMG[c]))
    return _img[c]


def funcs(c, root):
    """name -> (addr, size, [param names]) from the corpus headers + signatures"""
    if c in _funcs: return _funcs[c]
    out = {}
    for f in sorted(glob.glob(os.path.join(root, DIR[c], 'ppc', 'part_*.c'))):
        L = open(f, errors='replace').read().split('\n')
        for i, l in enumerate(L):
            m = re.match(r'^/\* (\S+) @ 0x([0-9a-fA-F]+) \((\d+) bytes\) \*/', l)
            if not m: continue
            ps = []
            for j in range(i + 1, min(i + 4, len(L))):
                s = re.match(r'^\w[\w\s\*]*?\b[A-Za-z_]\w*\s*\(([^)]*)\)\s*$', L[j])
                if s:
                    ps = [p.strip() for p in s.group(1).split(',')] if s.group(1).strip() else []; break
            out[m.group(1)] = (int(m.group(2), 16), int(m.group(3)), ps)
    _funcs[c] = out
    return out


def insns(c, addr, size):
    d = image(c).read(addr, size); out = []
    for o in range(0, size - 3, 4):
        ins = list(md.disasm(d[o:o + 4], addr + o))
        out.append((addr + o, ins[0].mnemonic, ins[0].op_str) if ins else (addr + o, '.long', ''))
    return out


def reg(s):
    m = re.fullmatch(r'r(\d+)', s.strip()); return int(m.group(1)) if m else None


def memop(s):
    m = re.fullmatch(r'\s*(-?(?:0x)?[0-9a-fA-F]+)\((r\d+)\)\s*', s)
    return (int(m.group(1), 0), int(m.group(2)[1:])) if m else None


def reach(c, root, name, pidx, depth=0, seen=()):
    """(max end offset reached through parameter pidx, notes list)"""
    F = funcs(c, root)
    if name not in F or depth > 3 or (name, pidx) in seen: return 0, ['no function %s' % name if name not in F else 'depth']
    addr, size, _ = F[name]; notes = []; best = 0
    al = {3 + pidx: 0}; slot = {}; consts = {}
    byaddr = {a: n for n, (a, s, p) in F.items()}
    for pc, mn, ops in insns(c, addr, size):
        a = [x.strip() for x in re.split(r',(?![^()]*\))', ops)] if ops else []
        if mn in ('mr', 'or') and len(a) >= 2 and mn == 'mr' or (mn == 'or' and len(a) == 3 and a[1] == a[2]):
            d, s = reg(a[0]), reg(a[1])
            if d is not None and s in al: al[d] = al[s]
            else: al.pop(d, None)
            consts.pop(d, None); continue
        if mn == 'addi' and len(a) == 3:
            d, s = reg(a[0]), reg(a[1])
            try: k = int(a[2], 0)
            except ValueError: k = None
            if s in al and k is not None: al[d] = al[s] + k
            else: al.pop(d, None)
            if s == 0 or a[1] == '0': consts[d] = k
            else: consts.pop(d, None)
            continue
        if mn == 'li' and len(a) == 2:
            d = reg(a[0]); al.pop(d, None)
            try: consts[d] = int(a[1], 0)
            except ValueError: consts.pop(d, None)
            continue
        if mn in LOAD or mn == 'lwz':
            m = memop(a[1]) if len(a) == 2 else None
            if m:
                d, b = m; r = reg(a[0]); w = LOAD[mn]
                if b in al:
                    best = max(best, al[b] + d + w)
                if b == 1 and mn in ('lwz',) and d in slot and r is not None:
                    al[r] = slot[d]; consts.pop(r, None); continue
                if mn in STORE:
                    if b == 1 and r in al: slot[d] = al[r]
                else:
                    al.pop(r, None); consts.pop(r, None)
                continue
        if mn in ('lmw', 'stmw') and len(a) == 2:
            m = memop(a[1]); r = reg(a[0])
            if m and m[1] in al: best = max(best, al[m[1]] + m[0] + 4 * (32 - r))
            if mn == 'lmw':
                for x in range(r, 32): al.pop(x, None)
            continue
        if mn in INDEXED and len(a) == 3:
            if reg(a[1]) in al or reg(a[2]) in al: notes.append('INDEXED %s at %x' % (mn, pc))
            if mn.startswith('l'): al.pop(reg(a[0]), None)
            continue
        if mn in ('bl', 'bla'):
            tgt = None
            try: tgt = int(a[0], 0)
            except Exception: pass
            hit = [(r, al[r]) for r in range(3, 11) if r in al]
            if hit:
                if tgt in byaddr:
                    for r, k in hit:
                        sub, nn = reach(c, root, byaddr[tgt], r - 3, depth + 1, seen + ((name, pidx),))
                        if sub: best = max(best, k + sub)
                        notes += ['%s->%s(p%d)+%d:%d' % (name, byaddr[tgt], r - 3, k, sub)] + nn
                else:
                    n5 = consts.get(5)
                    hit_ptr = [(r, k) for r, k in hit if r in (3, 4)]
                    if n5 is not None and hit_ptr:
                        for r, k in hit_ptr: best = max(best, k + n5)
                        notes.append('stub call at %x len %d' % (pc, n5))
                    else:
                        notes.append('UNKNOWN-CALL at %x (target %s, aliased r%s)' % (pc, hex(tgt) if tgt else '?', ','.join(str(r) for r, k in hit)))
            for r in list(al):
                if r <= 12: del al[r]
            for r in list(consts):
                if r <= 12: del consts[r]
            continue
        # any other instruction: its destination (operand 0) loses its alias (stores/compares/branches have no register destination)
        if a and mn not in STORE and not mn.startswith(('cmp', 'b', 'mt', 'st')) and reg(a[0]) is not None:
            al.pop(reg(a[0]), None); consts.pop(reg(a[0]), None)
    return best, notes


def main():
    root = os.environ.get('SRC_ROOT', 'Userspace'); rev = {v: k for k, v in DIR.items()}; cache = {}
    for l in open(sys.argv[1]):
        p = l.rstrip('\n').split('\t')
        if p[0] != 'PTR': continue
        _, loc, caller, local, size, callee, param, srcreach = p
        c = rev[loc.split('/')[0]]; F = funcs(c, root); size = int(size)
        if callee not in F:                       # an import: the callee lives in another corpus (GLEngine -> libGLProgrammability)
            for c2 in ('glprog', 'gld', 'gleng'):
                if callee in funcs(c2, root) and param in funcs(c2, root)[callee][2]: c = c2; F = funcs(c, root); break
        if callee not in F or param not in F[callee][2]:
            print('\t'.join(['STOCKREACH', c, caller, local, str(size), callee, param, srcreach, '?', 'UNKNOWN', 'callee/param not in corpus'])); continue
        k = (c, callee, param)
        if k not in cache: cache[k] = reach(c, root, callee, F[callee][2].index(param))
        r, notes = cache[k]
        unb = any(n.startswith(('INDEXED', 'UNKNOWN-CALL')) for n in notes)
        verdict = 'UNBOUNDED' if unb and r <= size else ('CONFIRMED' if r > size else 'BENIGN')
        print('\t'.join(['STOCKREACH', c, caller, local, str(size), callee, param, srcreach, str(r), verdict, '; '.join(notes)[:300]]))
    return 0


if __name__ == '__main__':
    sys.exit(main())
