#!/usr/bin/env python3
"""indirect_row_classify.py STOCK_DIS REBUILT_DIS CORPUS_PPC_DIR - classifies the MEMREG rows of indirect_contract_compare.py --funcwide (issue #312 criterion 1).

A stock register that the window loads from a field but that is NOT an argument of the indirect callee cannot matter. Argument registers are assigned contiguously: r3..r(2+nGPR) and
f1..f(nFPR), where the callee's arity is at least the highest register the call passes. A flagged register rK (K>=4) / fK is a plausible argument only if every lower argument register of its
class is either defined in the site's window or an incoming argument of the function itself (pass-through, counted from the corpus prototype). If a lower register is neither, the compiler
cannot have intended rK as an argument (a gap) - the load feeds something else (the call-target base, a constant used by a conversion, a stale value) - class GAP. Remaining rows are
printed as OPEN for a hand read against the stock disassembly. Output: kind function site detail."""
import re, sys, glob, collections
sys.argv, args = sys.argv[:1], sys.argv[1:]
import importlib.util
spec = importlib.util.spec_from_file_location('icc', __file__.replace('indirect_row_classify', 'indirect_contract_compare'))
src = open(spec.origin).read().replace('\nmain()\n', '\n')
icc = {}; exec(compile(src, spec.origin, 'exec'), icc)
parse, sites, sig, memop, LOADS = icc['parse'], icc['sites'], icc['sig'], icc['memop'], icc['LOADS']
S = parse(args[0]); R = parse(args[1])
FNHDR = re.compile(r'^/\* (\S+) @ 0x[0-9a-f]+')
proto = {}
for f in sorted(glob.glob(args[2] + '/part_*.c')):
    L = open(f, errors='replace').read().split('\n')
    for i, l in enumerate(L):
        m = FNHDR.match(l)
        if not m: continue
        names = re.match(r'^\S+\s+\**(\w+)\(([^)]*)\)', L[i + 1]) if i + 1 < len(L) else None
        if not names: continue
        params = [p.strip() for p in names.group(2).split(',') if p.strip()]
        types = {}
        for j in range(i + 2, min(i + 2 + len(params) + 2, len(L))):
            t = re.match(r'^\s+(\w[\w ]*?)\s*(\**)\s*(\w+)\s*;', L[j])
            if t: types[t.group(3)] = t.group(1)
        nf = sum(1 for p in params if types.get(p, '') in ('float', 'double'))
        proto[m.group(1)] = (len(params) - nf, nf)
def defined(win):
    d = set()
    for a, op, ar in win:
        if op.startswith(('st', 'cmp', 'fcmp', 'b', 'mt')) and not op.startswith(('stw', 'stb', 'sth')) or op.startswith(('stw', 'stb', 'sth', 'stf', 'cmp', 'fcmp', 'b', 'mt')): continue
        m = re.match(r'(r|f)(\d+)', ar.split(',')[0].strip())
        if m: d.add((m.group(1), int(m.group(2))))
    return d
cls = collections.Counter(); out = []
for f, sins in S.items():
    if f not in R or not sins: continue
    ss = sites(sins); rs = sites(R[f])
    if len(ss) != len(rs): continue
    nG, nF = proto.get(f.lstrip('_'), proto.get(f, (None, None)))
    if nG is None: nG, nF = 8, 0
    froffs = set()
    for a_, op_, ar_ in R[f]:
        if op_ == 'addi' and ar_.count(',') >= 2: froffs.add(ar_.split(';')[0].split(',')[2].strip().lower())
        if op_ in LOADS:
            m_ = memop(ar_)
            if m_ and m_[3] != 'r1': froffs.add(m_[2].lower())
    for i, ((sa, sop, sw), (ra, rop, rw)) in enumerate(zip(ss, rs)):
        sv, sst, _ = sig(sw); rv, rst, _ = sig(rw); D = defined(sw)
        for (k, r), v in sorted(sv.items()):
            if v[0] != 'ld' or not ((k == 'r' and 4 <= r <= 10) or (k == 'f' and 1 <= r <= 13)): continue
            if rv.get((k, r)) == v or str(v[1]).lower() in froffs: continue
            if k == 'r': lower = [j for j in range(4, r) if ('r', j) not in D and j > 2 + nG]
            else: lower = [j for j in range(1, r) if ('f', j) not in D and j > nF]
            c = 'GAP' if lower else 'OPEN'
            cls[c] += 1
            out.append((c, f, i, '%s%d<-%s lower-undefined %s (incoming %dG %dF)' % (k, r, v[1], lower, nG, nF)))
for o in out: print('%s\t%s\t#%d\t%s' % o)
print('# ' + ' '.join('%s %d' % kv for kv in sorted(cls.items())))
