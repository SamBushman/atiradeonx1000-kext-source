#!/usr/bin/env python3
"""Classify the open (NOT-ESTABLISHED / NO-EVIDENCE) ledger rows by primary blocking reason. H, Dec 19.
Usage: python3 Tools/userspace/classify_open_rows.py   (from the repo root; reads Userspace/PROOF_LEDGER.tsv and proof_inputs/)"""
import collections, re
U = 'Userspace/'; PI = U + 'proof_inputs/'
rows = [l.rstrip('\n').split('\t') for l in open(U + 'PROOF_LEDGER.tsv')][1:]
unreach = collections.Counter()
for l in open(PI + 'unreached_not_run.tsv'):
    if l.startswith('#'): continue
    q = l.split('\t'); unreach[(q[1], q[2])] += 1
v5 = {}
for l in open(PI + 'v5_real_run_column.tsv'):
    q = l.rstrip('\n').split('\t')
    if q[0] != 'row': v5.setdefault(q[0], set()).add(q[9])
stub = set(); moves = {}
for l in open(PI + 'state_moves.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 4:
        moves[(q[0], q[1])] = q[4]
        if 'stub' in q[4].lower(): stub.add((q[0], q[1]))
for l in open(PI + 'stub_dependencies_dec18.txt'):
    m = re.match(r'STUBHELD (\S+)', l)
    if m: stub.add(('libGLProgrammability', m.group(1)))
ext = {}
for l in open(PI + 'extent_check.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 5: ext[(q[0], q[2])] = q[5]
C = collections.defaultdict(lambda: [0, 0])
for r in rows:
    if r[5] not in ('NOT-ESTABLISHED', 'NO-EVIDENCE'): continue
    corp, fn, shape, st, de, hs = r[0], r[1], r[4], r[5], r[9], r[15]
    size = int(r[3]) if r[3].isdigit() else 0; key = (corp, fn)
    if st == 'NO-EVIDENCE':
        cls = 'A0 never run, no head counterpart' if hs == 'NO-HEAD' else ('A1 never run, small leaf/call' if shape in ('leaf', 'calls') and size <= 256 else 'A2 never run, loops or large')
    elif key in stub: cls = 'E stubbed/unclosed callee'
    elif de == 'UNINFORMATIVE': cls = 'B all trials fault early'
    elif de == 'DIFF': cls = 'H unexplained DIFF'
    elif unreach.get(key, 0) > 0 or 'screen-only' in v5.get(fn, ()): cls = 'C blocks unreached'
    elif 'rot-undiscriminated' in v5.get(fn, ()): cls = 'D rot not discriminating'
    elif ext.get(key) == 'TRUNCATED' or 'SHORT' in moves.get(key, ''): cls = 'F short extent'
    elif de == 'AGREE-CTL-NOCOV': cls = 'G1 agreement+controls, no coverage'
    elif de == 'AGREE-NOCOV': cls = 'G2 agreement only'
    else: cls = 'F short extent'
    C[(cls, corp)][0] += 1; C[(cls, corp)][1] += size
for k in sorted(C): print(k[0].ljust(40), k[1].ljust(22), *C[k])
print(sum(v[0] for v in C.values()))
