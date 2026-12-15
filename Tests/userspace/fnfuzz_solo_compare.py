#!/usr/bin/env python3
"""Compare two FNFUZZ_SOLO runs (S image alone, R image alone) of the same ledger and trials.
usage: fnfuzz_solo_compare.py S.out R.out [ledger.tsv]   (with a ledger, rows whose return column is `v` ignore r3, as the harness does)
Each file holds `AT`/`DT` lines (FNFUZZ_LISTDIFFS=2) of a solo run: `AT <name> trial T mode M: stock st=.. r3=.. dg=.. | rebuilt st=.. r3=.. dg=.. | args ...`
(both halves are the same image). A trial differs when (status, r3, digest) of the two runs differ. Prints `DIFF name n/total first trial ...` lines and a summary."""
import re, sys, collections
pat = re.compile(r'^(?:AT|DT) (\S+)\s+trial (\d+) mode (\d+)\S*: stock st=(\d+) r3=([0-9a-f]+) dg=([0-9a-f]+)')
def load(fn):
    d = {}
    for line in open(fn, errors='replace'):
        m = pat.match(line)
        if m: d[(m.group(1), int(m.group(2)), int(m.group(3)))] = (m.group(4), m.group(5), m.group(6))
    return d
a, b = load(sys.argv[1]), load(sys.argv[2])
void = set()
if len(sys.argv) > 3:
    for ln in open(sys.argv[3]):
        f = ln.rstrip('\n').split('\t')
        if not ln.startswith('#') and len(f) >= 7 and f[6].strip()[:1] == 'v': void.add(f[1])
keys = sorted(set(a) & set(b)); only = len(set(a) ^ set(b))
per = collections.OrderedDict()
for k in keys:
    n = per.setdefault(k[0], [0, 0, None]); n[1] += 1
    ka = (a[k][0], a[k][2]) if k[0] in void else a[k]; kb = (b[k][0], b[k][2]) if k[0] in void else b[k]
    if ka != kb:
        n[0] += 1
        if n[2] is None: n[2] = (k, a[k], b[k])
for name, (nd, tot, first) in per.items():
    if nd: print("DIFF %-44s %d differ / %d trials; first trial %d mode %d: S st=%s r3=%s dg=%s | R st=%s r3=%s dg=%s" % (name, nd, tot, first[0][1], first[0][2], *first[1], *first[2]))
print("solo compare: %d functions, %d trial records, %d unmatched records, %d functions differ" % (len(per), len(keys), only, sum(1 for v in per.values() if v[0])))
