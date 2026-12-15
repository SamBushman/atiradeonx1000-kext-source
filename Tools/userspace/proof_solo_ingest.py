#!/usr/bin/env python3
"""proof_solo_ingest.py - turn F's FNFUZZ_SOLO comparison outputs into proof-ledger run evidence.

  proof_solo_ingest.py --run-id ID --corpus C --ledger LEDGER.tsv --head compare_head.txt --copy compare_copy.txt --rot compare_rot.txt \
        --outdir Userspace/proof_inputs/runs/solo --manifest Userspace/proof_inputs/runs.tsv --trials N --ref EVIDENCE_REF [--coverage coverage.tsv]
Inputs are the output of Tests/userspace/fnfuzz_solo_compare.py (lines `DIFF name n differ / T trials ...`, final `solo compare: F functions, ...`): a ledger function that
is not listed is the one with 0 differing trials. head = stock-solo vs head-solo, copy = stock vs byte copy of stock (control: must be 0), rot = stock vs head with the
ledger offsets rotated by one row (control: must differ). Writes `DIFF/SAMEDIFF/ROTDIFF <run-id> name` lines and one manifest row; proof_ledger.py then derives per row:
copy differs -> UNCOVERED (stock differs from its own copy), head DIFF -> NOT-ESTABLISHED unless classified, agree + clean copy + differing rot (+ full block coverage) -> VERIFIED-DIFFERENTIAL."""
import argparse, os, re, shutil


def diffs(path):
    out = set(); funcs = None
    for l in open(path, errors='replace'):
        m = re.match(r'DIFF (\S+)\s+\d+ differ', l)
        if m: out.add(m.group(1))
        m = re.match(r'solo compare: (\d+) functions', l)
        if m: funcs = int(m.group(1))
    return out, funcs


def main():
    ap = argparse.ArgumentParser()
    for k in ('run-id', 'corpus', 'ledger', 'head', 'copy', 'rot', 'outdir', 'manifest', 'ref'): ap.add_argument('--' + k, required=True)
    ap.add_argument('--trials', default='150'); ap.add_argument('--coverage', default='none')
    a = ap.parse_args()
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
