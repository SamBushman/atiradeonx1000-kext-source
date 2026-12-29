#!/usr/bin/env python3
"""test_ruc_numonly.py (fork H, coordinator ruling Dec 28): proves ruc_numeric_only.tsv cannot raise the strict count.
Takes every (corpus, function, run) that the current PROOF_LEDGER.tsv notes as refused for 'typed v but the stock audit says r3/f1 is defined' (the exact rows a numeric-only typed-v run would apply to), feeds ALL of them to the generator as numeric-only credits via PROOF_NUMONLY_FILE, and asserts: strict(with) <= strict(PROOF_NUMONLY_OFF=1). The generator itself also asserts that no numeric-only row ends strict. Regenerates normally at the end so the tree is left as it was."""
import os, re, subprocess, sys, tempfile
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
GEN = os.path.join(ROOT, 'Tools', 'userspace', 'proof_ledger.py')
LED = os.path.join(ROOT, 'Userspace', 'PROOF_LEDGER.tsv')
def strict(env_extra, expect_gate_exit=False):
    env = dict(os.environ); env.update(env_extra)
    out = subprocess.run([sys.executable, GEN], cwd=ROOT, env=env, capture_output=True, text=True)
    if expect_gate_exit:
        assert out.returncode != 0 and 'class NUMONLY but no typed-v numeric-only run is recorded' in (out.stderr + out.stdout), 'OFF leg must exit in the NUMONLY gate'
        return None
    if out.returncode != 0: sys.exit('generator failed: ' + (out.stderr or out.stdout)[-600:])
    m = re.findall(r'^  strict (\d+) \+ DEVIATION-TESTED (\d+) = (\d+)', out.stdout, re.M)
    return int(m[-1][0])
rows = set()
for l in open(LED):
    q = l.split('\t')
    for r in re.findall(r'run (\S+): ledger row typed v but the stock audit', l):
        if len(q) > 5: rows.add((q[0], q[1], r))
with tempfile.TemporaryDirectory() as td:
    f = os.path.join(td, 'numonly.tsv')
    real = [l for l in open(os.path.join(ROOT, 'Userspace', 'proof_inputs', 'ruc_numeric_only.tsv')) if l.strip() and not l.startswith('#')]
    open(f, 'w').write(''.join(real) + ''.join('%s\t%s\t%s\ttest\n' % r for r in sorted(rows)))
    strict({'PROOF_NUMONLY_OFF': '1'}, expect_gate_exit=True)   # OFF leg: the generator's NUMONLY gate must fire (recorded numeric-only runs are ignored)
    off = strict({'PROOF_NUMONLY_OFF': '1', 'PROOF_NUMONLY_GATE_OFF': '1'})   # test-only: same OFF leg with only the exit disabled, to read its strict count
    on = strict({'PROOF_NUMONLY_FILE': f})
base = strict({})
print('numeric-only entries fed: %d; strict with numeric-only OFF %d, ON %d, normal run %d' % (len(rows), off, on, base))
assert on <= off, 'numeric-only credit RAISED strict (%d > %d)' % (on, off)
assert base == off, "normal run differs from numeric-only OFF"
print('PASS: numeric-only credit cannot raise strict')
