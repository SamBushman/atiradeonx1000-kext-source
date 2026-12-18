#!/usr/bin/env python3
"""proof_solo_ingest.py - turn F's FNFUZZ_SOLO comparison outputs into proof-ledger run evidence.

  proof_solo_ingest.py --run-id ID --corpus C --ledger LEDGER.tsv --head compare_head.txt --copy compare_copy.txt --rot compare_rot.txt \
        --outdir Userspace/proof_inputs/runs/solo --manifest Userspace/proof_inputs/runs.tsv --trials N --ref EVIDENCE_REF [--coverage coverage.tsv]
Inputs are the output of Tests/userspace/fnfuzz_solo_compare.py (lines `DIFF name n differ / T trials ...`, final `solo compare: F functions, ...`): a ledger function that
is not listed is the one with 0 differing trials. head = stock-solo vs head-solo, copy = stock vs byte copy of stock (control: must be 0), rot = stock vs head with the
ledger offsets rotated by one row (control: must differ). Writes `DIFF/SAMEDIFF/ROTDIFF <run-id> name` lines and one manifest row; proof_ledger.py then derives per row:
copy differs -> UNCOVERED (stock differs from its own copy), head DIFF -> NOT-ESTABLISHED unless classified, agree + clean copy + differing rot (+ full block coverage) -> VERIFIED-DIFFERENTIAL."""
import argparse, os, re, shutil, sys


def diffs(path):
    out = set(); funcs = None
    for l in open(path, errors='replace'):
        m = re.match(r'DIFF (\S+)\s+\d+ differ', l)
        if m: out.add(m.group(1))
        m = re.match(r'solo compare: (\d+) functions', l)
        if m: funcs = int(m.group(1))
    return out, funcs


def from_verdicts(a):
    """F's per-row verdict tsv (Userspace/evidence_solo_dec15/<ledger>.tsv): id name verdict trials n14 control_differ mismatch_differ real_differ."""
    os.makedirs(a.outdir, exist_ok=True)
    allr = [l.rstrip('\n').split('\t') for l in open(a.verdicts) if l.strip() and not l.startswith('#')]
    hdr = next((r for r in allr if r[0] == 'id'), None)
    rows = [r for r in allr if r[0] != 'id']
    # in-process format has columns id name verdict common informative n14_excluded control_differ mismatch_differ real_differ (9); older has 8 (control at 5)
    sh = 1 if (hdr and len(hdr) >= 9) else 0
    if sh:   # in-process verdicts: only AGREE / DIFF rows are evidence; AGREE with < 50 common trials and every UNCOVERED-*/NO-ROT-CONTROL-* row is left out of the run
        for r in rows:   # strict: the verdict column is taken exactly as F wrote it; nothing is inferred from the rot columns (Dec 17)
            v = r[2]
            if not (v in ('AGREE', 'DIFF') or v.startswith('UNCOVERED') or v.startswith('NO-ROT-CONTROL') or v.startswith('AGREE-EXCL')): sys.exit('proof_solo_ingest: unknown verdict %r in row %s %s' % (v, r[0], r[1]))
            if v == 'AGREE' and (int(r[4]) < 50 or int(r[6]) != 0 or int(r[7]) < 1 or int(r[8]) != 0): sys.exit('proof_solo_ingest: AGREE row %s %s violates informative>=50 / control_differ 0 / mismatch_differ>=1 / real_differ 0: %s' % (r[0], r[1], r[3:9]))
        rows = [r for r in rows if r[2] == 'DIFF' or r[2] == 'AGREE']
        a.trials = str(min([int(r[4]) for r in rows if r[2] == 'AGREE'] + [150]))
    led = os.path.join(a.outdir, a.run_id + '_ledger.tsv')
    with open(led, 'w') as o:
        for r in rows: o.write('\t'.join([r[0], r[1], '-', '-', '-', '-', '-']) + '\n')
    dpath = os.path.join(a.outdir, a.run_id + '_diffs.tsv'); nd = 0
    with open(dpath, 'w') as o:
        for r in rows:
            v, ctl, mm, real = r[2], int(r[5 + sh]), int(r[6 + sh]), int(r[7 + sh])
            if v == 'DIFF': o.write('DIFF\t%s\t%s\n' % (a.run_id, r[1])); nd += 1
            if v.startswith('UNCOVERED-status14'): o.write('UNINF\t%s\t%s\n' % (a.run_id, r[1]))
            if ctl > 0 or v == 'UNCOVERED-control-differs': o.write('SAMEDIFF\t%s\t%s\n' % (a.run_id, r[1]))
            if mm > 0: o.write('ROTDIFF\t%s\t%s\n' % (a.run_id, r[1]))
    rel = lambda p: os.path.relpath(p, os.path.join(os.path.dirname(a.manifest), 'runs'))
    with open(a.manifest, 'a') as m:
        m.write('\t'.join([a.run_id, a.corpus, rel(led), '0', '0', 'solo', str(len(rows)), str(nd), a.run_id, rel(dpath), 'yes', '0:%d' % len(rows), a.coverage, a.ref,
                           'F solo-mode verdicts (one image per process); AGREE+clean control+differing mismatch', rel(dpath), a.run_id, a.trials]) + '\n')
    print('%s: %d rows, DIFF %d' % (a.run_id, len(rows), nd))


def from_g3(a):
    """F's G3 graph-spec verdicts (g3_verdicts.tsv: kind id name verdict trials informative control_differ mismatch_differ real_differ note).
    AGREE-GRAPHSPEC is accepted ONLY for the rz row ids listed in the g3 README table (a.g3_readme), never generally; every other verdict is dropped."""
    allowed = set()
    for l in open(a.g3_readme):
        m = re.match(r'\|\s*(\d+)\s+(\S+)\s*\|', l)
        if m: allowed.add((m.group(1), m.group(2)))
    if not allowed: sys.exit('proof_solo_ingest: no rows found in %s' % a.g3_readme)
    os.makedirs(a.outdir, exist_ok=True)
    first = lambda x: int(re.match(r'\s*(\d+)', x).group(1))
    rows = []
    for l in open(a.verdicts):
        r = l.rstrip('\n').split('\t')
        if len(r) < 9 or r[0] in ('kind', '') or r[0].startswith('#'): continue
        if r[3] != 'AGREE-GRAPHSPEC': continue
        if r[0] != 'rz' or (r[1], r[2]) not in allowed: sys.exit('proof_solo_ingest: AGREE-GRAPHSPEC row %s %s is not in the g3 README list' % (r[1], r[2]))
        if first(r[5]) < 50 or first(r[6]) != 0 or first(r[7]) < 1 or first(r[8]) != 0: sys.exit('proof_solo_ingest: g3 row %s %s violates informative>=50 / control 0 / mismatch>=1 / real 0: %s' % (r[1], r[2], r[4:9]))
        rows.append(r)
    if {(r[1], r[2]) for r in rows} != allowed: sys.exit('proof_solo_ingest: g3 verdicts do not cover exactly the README rows')
    led = os.path.join(a.outdir, a.run_id + '_ledger.tsv')
    with open(led, 'w') as o:
        for r in rows: o.write('\t'.join([r[1], r[2], '-', '-', '-', '-', '-']) + '\n')
    dpath = os.path.join(a.outdir, a.run_id + '_diffs.tsv')
    with open(dpath, 'w') as o:
        for r in rows: o.write('ROTDIFF\t%s\t%s\n' % (a.run_id, r[2]))
    trials = min(first(r[5]) for r in rows)
    rel = lambda p: os.path.relpath(p, os.path.join(os.path.dirname(a.manifest), 'runs'))
    with open(a.manifest, 'a') as m:
        m.write('\t'.join([a.run_id, a.corpus, rel(led), '0', '0', 'solo', str(len(rows)), '0', a.run_id, rel(dpath), 'yes', '0:%d' % len(rows), a.coverage, a.ref,
                           'F graph-spec verdicts AGREE-GRAPHSPEC (spec glp_g3): clean control + differing rot; closure holds only under the spec', rel(dpath), a.run_id, str(trials)]) + '\n')
    print('%s: %d AGREE-GRAPHSPEC rows, trials %d' % (a.run_id, len(rows), trials))


def main():
    ap = argparse.ArgumentParser()
    for k in ('run-id', 'corpus', 'outdir', 'manifest', 'ref'): ap.add_argument('--' + k, required=True)
    for k in ('ledger', 'head', 'copy', 'rot', 'verdicts'): ap.add_argument('--' + k)
    ap.add_argument('--trials', default='150'); ap.add_argument('--coverage', default='none')
    ap.add_argument('--g3-readme')
    a = ap.parse_args()
    if a.g3_readme: return from_g3(a)
    if a.verdicts: return from_verdicts(a)
    os.makedirs(a.outdir, exist_ok=True)
    led = os.path.join(a.outdir, os.path.basename(a.ledger)); shutil.copy(a.ledger, led)
    rows = [l.split('\t')[1] for l in open(a.ledger) if l.strip() and not l.startswith('#') and len(l.split('\t')) > 5]
    h, nf = diffs(a.head); c, _ = diffs(a.copy); r, _ = diffs(a.rot)
    dpath = os.path.join(a.outdir, a.run_id + '_diffs.tsv')
    with open(dpath, 'w') as o:
        for n in sorted(h): o.write('DIFF\t%s\t%s\n' % (a.run_id, n))
        for n in sorted(c): o.write('SAMEDIFF\t%s\t%s\n' % (a.run_id, n))
        for n in sorted(r): o.write('ROTDIFF\t%s\t%s\n' % (a.run_id, n))
    rel = lambda p: os.path.relpath(p, os.path.join(os.path.dirname(a.manifest), 'runs'))
    with open(a.manifest, 'a') as m:
        m.write('\t'.join([a.run_id, a.corpus, rel(led), '0', '0', 'solo', str(len(rows)), str(len(h)), a.run_id, rel(dpath), 'yes', '0:%d' % len(rows), a.coverage, a.ref,
                           'solo mode (one image per process, same-length argv/env), %s trials/row' % a.trials, rel(dpath), a.run_id]) + '\n')
    print('%s: %d ledger rows, head DIFF %d, copy-control DIFF %d, rot DIFF %d (compare says %s functions)' % (a.run_id, len(rows), len(h), len(c), len(r), nf))


if __name__ == '__main__':
    main()
