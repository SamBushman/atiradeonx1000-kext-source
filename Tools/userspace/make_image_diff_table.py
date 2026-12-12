#!/usr/bin/env python3
"""make_image_diff_table.py CLASSIFY.tsv FIXLIST.txt OUT.tsv [MANUAL.tsv] - per-function evidence table for a #324 image diff.

CLASSIFY.tsv = image_diff_classify.py output; FIXLIST.txt = fix_r3_returns.py's per-row FIX/SKIP list (col 4 = C name); MANUAL.tsv (optional) =
`function<TAB>reason` overrides for individually analysed functions. Symbols are matched to fixer rows by their C name, demangled with c++filt
for `__Z...` symbols. Every row gets: class, whether the fixer edited it, the mnemonic delta and a stated reason."""
import sys, re, subprocess
cl, fixf, out = sys.argv[1:4]
manual = {}
if len(sys.argv) > 4:
    for l in open(sys.argv[4]):
        f = l.rstrip('\n').split('\t')
        if len(f) >= 2 and not l.startswith('#'): manual[f[0]] = f[1]
fix = {}
for l in open(fixf):
    f = l.rstrip('\n').split('\t')
    if len(f) > 3: fix[f[3]] = (f[0], f[1])
def cname(sym):
    if sym.startswith('__Z'):
        d = subprocess.run(['c++filt'], input=sym[1:], capture_output=True, text=True).stdout.strip()
        return re.sub(r'\(.*$', '', d).replace('::', '__')
    return sym
rows = []
for l in open(cl):
    if l.startswith('#'): continue
    k, c, o, n, d = (l.rstrip('\n').split('\t') + [''] * 5)[:5]
    st = fix.get(k) or fix.get(cname(k)) or fix.get(k.lstrip('_')) or fix.get(k[1:])
    if st and st[0] == 'FIX': ed = 'edited by fixer (%s)' % st[1][:30]
    elif st: ed = 'SKIPPED by fixer'
    else: ed = 'not a fixer row under this name'
    if k in manual: why = manual[k]
    elif c == 'REGALLOC': why = 'operands identical after masking register numbers: only register assignment changed'
    elif c == 'MOVES': why = 'calls and float mix unchanged; delta is register copies / branch layout only: ' + d
    elif c == 'FRAME': why = 'calls and float mix unchanged; delta adds stack/frame traffic (rr_ held across calls, one more saved register / slot): ' + d
    else: why = 'UNEXPLAINED'
    if not ed.startswith('edited') and k not in manual: why += ' [function itself not edited: shift from an edit elsewhere in the TU or a changed callee type; not individually proven]'
    rows.append((k, c, ed, o, n, d, why))
with open(out, 'w') as f:
    f.write('# function\tclass\tsource edit\told_insns\tnew_insns\tmnemonic delta\treason\n')
    for r in rows: f.write('\t'.join(r) + '\n')
import collections
print(len(rows), dict(collections.Counter(r[1] for r in rows)), 'UNEXPLAINED:', sum(1 for r in rows if r[6] == 'UNEXPLAINED'), file=sys.stderr)
