#!/usr/bin/env python3
"""image_shift_classify.py OLD_DIS NEW_DIS [OUT.tsv] - split the differing functions of two builds into
  SHIFT  every differing instruction line differs only by address constants that move with the layout (0 unexplained lines)
  OTHER  at least one line (or the instruction count) differs in a way no layout shift explains

OLD_DIS / NEW_DIS are `otool -tV` dumps (same input as image_function_diff.py). Functions are paired by label, lines by position.
A line is 'explained' when mnemonic, registers and symbol names are equal and every numeric operand that differs does so by
  * Dt  = the function's own text shift (new start - old start): intra-function branch targets, bcl targets,
  * Ds-Dt (lo16) / hi16 of it: PIC-relative data offsets (addis rX,r31,hi / addi,lwz,stw,... lo),
  * Ds  = the data/global shift: absolute data addresses (lis/ori pairs),
and bl/b targets that resolve to the same function name. Ds is not assumed: it is the most frequent (delta + Dt) mod 0x10000
over all differing numeric operands (printed). Everything else is OTHER and is listed with its first unexplained lines."""
import re, sys, os, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from width_audit import load_ours  # noqa

TOK = re.compile(r'0x[0-9a-f]+|-?\d+|[A-Za-z_][A-Za-z_0-9.$]*')
REGRE = re.compile(r'^(?:r\d+|f\d+|cr\d|lr|ctr|xer|v\d+)$')


def toks(o):
    return TOK.findall(o)


def isnum(t):
    return t.startswith('0x') or re.match(r'-?\d+$', t) is not None


def val(t):
    return int(t, 16) if t.startswith('0x') else int(t)


NM = {'o': {}, 'n': {}}
NOWIN = bool(os.environ.get('SHIFT_NO_WINDOW'))


def split(o, side='o'):
    """shape (register tokens in order) + numbers; a symbol token is the address otool found equal to the operand value, so it is a number (its nm address)"""
    d = NM[side]; shape = []; nums = []
    for t in toks(o):
        if isnum(t): nums.append(val(t))
        elif not REGRE.match(t) and t in d: nums.append(d[t])
        else: shape.append(t)
    return shape, nums


def resolver(funcs):
    return {v[0][0]: k for k, v in funcs.items() if v}


def nm_shifts(po, pn):
    """distinct address shifts of the NON-text symbols (type letter not T/t) present in both nm outputs"""
    def rd(p):
        d = {}
        for l in open(p):
            q = l.split()
            if len(q) == 3 and re.match(r'[0-9a-f]{8}$', q[0]): d.setdefault(q[2], (int(q[0], 16), q[1]))
        return d
    A, B = rd(po), rd(pn)
    return sorted({B[k][0] - A[k][0] for k in A if k in B and A[k][1] not in 'Tt'})


def main():
    a = [x for x in sys.argv[1:] if not x.startswith('--')]
    old = load_ours(a[0]); new = load_ours(a[1]); out = a[2] if len(a) > 2 and a[2] != '-' else None
    DSET = nm_shifts(a[3], a[4]) if len(a) > 4 else []
    if len(a) > 4:
        for side, pth in (('o', a[3]), ('n', a[4])):
            for l in open(pth):
                q = l.split()
                if len(q) == 3 and re.match(r'[0-9a-f]{8}$', q[0]): NM[side].setdefault(q[2], int(q[0], 16))
    print('data-symbol shifts from nm:', ', '.join(hex(x) for x in DSET))
    ro, rn = resolver(old), resolver(new)
    # pass 1: collect candidate Ds
    hist = collections.Counter(); fhist = collections.defaultdict(set)
    pairs = {}
    for k in old:
        if k not in new or not old[k] or not new[k] or len(old[k]) != len(new[k]): continue
        Dt = new[k][0][0] - old[k][0][0]
        lines = []
        for (ao, mo, oo), (an, mn, on) in zip(old[k], new[k]):
            if (mo, oo) == (mn, on): continue
            so, no = split(oo, 'o'); sn, nn = split(on, 'n')
            lines.append((ao, mo, oo, an, mn, on))
            if mo == mn and so == sn and len(no) == len(nn):
                for x, y in zip(no, nn):
                    if x != y and abs(x) > 0xff: hist[((y - x) + Dt) & 0xffff] += 1; fhist[((y - x) + Dt) & 0xffff].add(k)
        pairs[k] = (Dt, lines)
    Ds = hist.most_common(1)[0][0] if hist else 0
    print('Ds (mod 0x10000, most frequent delta+Dt): 0x%x  (top: %s)' % (Ds, ', '.join('0x%x:%d' % kv for kv in hist.most_common(4))))
    LAY = sorted(v for v, fs in fhist.items() if len(fs) >= 2)
    print('layout shifts (delta+Dt mod 0x10000) seen in >=2 functions: %d values; top by function count: %s' % (len(LAY), ', '.join('0x%x:%d' % (v, len(fhist[v])) for v in sorted(LAY, key=lambda v: -len(fhist[v]))[:8])))
    res = []; WIN = []
    nshift = nother = 0; lines_total = lines_expl = 0
    for k in old:
        if k not in new: continue
        if not old[k] or not new[k]: continue
        if len(old[k]) != len(new[k]):
            res.append((k, 'OTHER', 'length %d -> %d' % (len(old[k]), len(new[k])))); nother += 1; continue
        if k not in pairs: continue
        Dt, lines = pairs[k]
        if not lines: continue
        bad = []
        for (ao, mo, oo, an, mn, on) in lines:
            lines_total += 1
            so, no = split(oo, 'o'); sn, nn = split(on, 'n')
            ok = (mo == mn and so == sn and len(no) == len(nn)); wonly = False
            if ok:
                for x, y in zip(no, nn):
                    if x == y: continue
                    d = y - x
                    sbases = [Dt, Ds, Ds - Dt] + DSET + [x - Dt for x in DSET]
                    wbases = [] if NOWIN else [0x1000 + e - Dt for e in range(-8, 9, 4)]
                    def hit(bases):
                        c = {b & 0xffff for b in bases}
                        his = set()
                        for base in bases:
                            his.add((base >> 16) & 0xffff); his.add(((base >> 16) + 1) & 0xffff); his.add(((base >> 16) - 1) & 0xffff)
                        return (d & 0xffff) in c or (d & 0xffff) in his or d in bases
                    if hit(sbases): continue
                    if hit(sbases + wbases):
                        wonly = True; continue
                    # bl/b to a function: same resolved name
                    if mo in ('bl', 'b') and ro.get(x) is not None and ro.get(x) == rn.get(y): continue
                    ok = False; break
            if not ok and mo in ('bl', 'b') and mn == mo:
                tx = re.findall(r'0x[0-9a-f]+', oo); ty = re.findall(r'0x[0-9a-f]+', on)
                if tx and ty and ro.get(int(tx[0], 16)) is not None and ro.get(int(tx[0], 16)) == rn.get(int(ty[0], 16)): ok = True
            if ok:
                lines_expl += 1
                if wonly: WIN.append((k, '%s %s -> %s %s (Dt=0x%x, delta+Dt=%s)' % (mo, oo, mn, on, Dt, ','.join('0x%x' % ((b - a + Dt) & 0xffff) for a, b in zip(no, nn) if a != b))))
            else: bad.append('%s %s -> %s %s' % (mo, oo, mn, on))
        if bad:
            res.append((k, 'OTHER', '%d of %d lines unexplained; first: %s' % (len(bad), len(lines), '; '.join(bad[:3])))); nother += 1
        else:
            res.append((k, 'SHIFT', '%d lines, 0 unexplained, Dt=%d' % (len(lines), Dt))); nshift += 1
    print('differing functions: SHIFT %d (0 unexplained lines), OTHER %d; differing lines %d, explained %d, unexplained %d' % (nshift, nother, lines_total, lines_expl, lines_total - lines_expl))
    print('lines explained ONLY by the +-8 page window: %d lines in %d functions' % (len(WIN), len({w[0] for w in WIN})))
    if out:
        with open(out + '.window_only', 'w') as f:
            for w in WIN: f.write('%s\t%s\n' % w)
        with open(out, 'w') as f:
            f.write('function\tclass\tdetail\n')
            for r in res: f.write('\t'.join(r) + '\n')
    for r in res:
        if r[1] == 'OTHER': print('  OTHER', r[0], r[2][:200])


if __name__ == '__main__':
    main()
