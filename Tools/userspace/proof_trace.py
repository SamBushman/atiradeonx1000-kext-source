#!/usr/bin/env python3
"""proof_trace.py - derive the TRACE-EQUIVALENT rows from F's unicorn trace-differential censuses (fork H, proof ledger).

  proof_trace.py --repo . --out Userspace/proof_inputs/trace/trace_rows.tsv

A row qualifies from a census file (Userspace/<C>/ppc/trace_diff_census*.tsv, tool Tools/userspace/emu/trace_diff.py) when runs > 0, IDENTICAL + REORDERED == runs
(no READ_SET / FAULT_* / EFFECTS / EMUERR / TIMEOUT / UNINIT / *_DEP trial) and at least one trial returned normally in both images (RET/RET in end_states: a row
that only faults identically proves equal crash behaviour, not equal function).  Any census row of the same name with FAULT_MISMATCH or EFFECTS disqualifies it.
REORDERED = same calls, same stores, same external reads between consecutive calls (order inside a call-free stretch differs): see the tier list in EVIDENCE_trace_diff.md.
These censuses ran against the image built from corpus commit 3c4e11b1 / us_3c4e11b1 (Nov 15-17), NOT the head image (IMAGES.md), so the class is stale-image evidence:
image column = 'pre-head'.  Rows from the libGL stub check re-executed on the head image (Tools/userspace/emu/libgl_stub_check.py, trace/libgl_stubcheck_head.txt) have image = 'head'.
TRACE-EQUIVALENT is NOT a closed state."""
import argparse, collections, csv, glob, os, re

CORP = [('GLEngine', 'GLEngine'), ('GLDriver', 'ATIRadeonX1000GLDriver'), ('libGLProgrammability', 'libGLProgrammability'), ('GA', 'ATIRadeonX1000GA'), ('VA', 'ATIRadeonX1000VADriver'), ('libGL', 'libGL')]

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--repo', default='.'); ap.add_argument('--out', required=True); ap.add_argument('--head-stubcheck'); ap.add_argument('--head-ledger'); ap.add_argument('--head-census', action='append', default=[], help='CORPUS:FILE census re-run on the head image (Userspace/proof_inputs/trace/census_head_*.tsv)')
    a = ap.parse_args()
    rows = []
    for key, d in CORP:
        good = {}; bad = set()
        for f in sorted(glob.glob(os.path.join(a.repo, 'Userspace', d, 'ppc', 'trace_diff_census*.tsv'))):
            hdr = None
            for l in open(f):
                p = l.rstrip('\n').split('\t')
                if l.startswith('#id'): hdr = p; hdr[0] = 'id'; continue
                if hdr is None or len(p) < len(hdr) - 4: continue
                r = dict(zip(hdr, p))
                try:
                    n = int(r['runs']); ident = int(r['IDENTICAL']); reo = int(r['REORDERED'])
                    fm = int(r['FAULT_MISMATCH']); ef = int(r['EFFECTS'])
                except (KeyError, ValueError): continue
                nm = r['name']
                if fm or ef: bad.add(nm)
                ret = sum(int(x.split(':')[1]) for x in r.get('end_states', '').split(',') if x.startswith('RET/RET:'))
                if n > 0 and ident + reo == n and ret > 0:
                    prev = good.get(nm)
                    if prev is None or n > prev[0]:
                        good[nm] = (n, ident, reo, ret, os.path.basename(f))
        for nm, (n, i, ro, ret, fn_) in sorted(good.items()):
            if nm in bad: continue
            rows.append((key, nm, 'pre-head', 'Userspace/%s/ppc/%s' % (d, fn_), '%d trials: %d IDENTICAL + %d REORDERED, %d returned in both images' % (n, i, ro, ret)))
    seen = {(r[0], r[1]) for r in rows}
    hb = collections.defaultdict(set); hg = {}; hall = set()
    for spec in a.head_census:
        key, f = spec.split(':', 1); hdr = None
        for l in open(os.path.join(a.repo, f)):
            p = l.rstrip('\n').split('\t')
            if l.startswith('#id'): hdr = p; hdr[0] = 'id'; continue
            if hdr is None or len(p) < len(hdr) - 4: continue
            r = dict(zip(hdr, p)); hall.add((key, r['name']))
            try: n = int(r['runs']); ident = int(r['IDENTICAL']); reo = int(r['REORDERED']); fm = int(r['FAULT_MISMATCH']); ef = int(r['EFFECTS'])
            except (KeyError, ValueError): continue
            if fm or ef: hb[key].add(r['name'])
            ret = sum(int(x.split(':')[1]) for x in r.get('end_states', '').split(',') if x.startswith('RET/RET:'))
            if n > 0 and ident + reo == n and ret > 0: hg[(key, r['name'])] = (n, ident, reo, ret, f)
    rows = [x for x in rows if not (x[2] == 'pre-head' and (x[0], x[1]) in hall)]      # a row re-run on the head image: the stale result no longer counts, whatever the new one is
    for (key, nm), (n, i, ro, ret, f) in sorted(hg.items()):
        if nm in hb[key]: continue
        rows = [x for x in rows if not (x[0] == key and x[1] == nm and x[2] == 'pre-head')]
        rows.append((key, nm, 'head', f, '%d trials on the HEAD image: %d IDENTICAL + %d REORDERED, %d returned in both images' % (n, i, ro, ret)))
    if a.head_stubcheck:
        bad = set(); 
        for l in open(a.head_stubcheck):
            m = re.match(r'(NOCALL|NOCELL|DIFF) (\S+)', l)
            if m: bad.add(m.group(2))
        for l in open(a.head_ledger):
            p = l.rstrip('\n').split('\t')
            if l.startswith('#') or len(p) < 2: continue
            nm = p[1]
            if (nm.startswith('_gl') or nm.startswith('gl') or nm.startswith('_CGL')) and nm not in bad:
                rows.append(('libGL', nm, 'head', 'Userspace/proof_inputs/trace/libgl_stubcheck_head.txt', 'stub tail-calls the same dispatch slot with the same forwarded registers in stock and head image; mismatch control 0/890 identical'))
    os.makedirs(os.path.dirname(a.out), exist_ok=True)
    with open(a.out, 'w') as o:
        o.write('#corpus\tname\timage\tevidence\tnote\n')
        for r in rows: o.write('\t'.join(r) + '\n')
    c = collections.Counter((r[0], r[2]) for r in rows)
    for k, v in sorted(c.items()): print(k, v)

if __name__ == '__main__': main()
