#!/usr/bin/env python3
"""specdev.py -- one-command spec-development accelerator (Fork G, Dec 20). NOT a credit source (native stays the credit source); it tells you in minutes whether a spec reaches the blocks.
  python3 specdev.py --spec SPEC --ledger LEDGER [--corpus gld|gleng] [--rows REGEX] [--trials 200] [--jobs 12] [--out DIR] [--stock IMG --head IMG] [--env 'EXTRA WORDS']
LEDGER = a fnfuzz ledger (rows: id, name, stock_addr, head_addr, size, argtypes, rettype; '#anchor' line first), e.g. H's rung3/.../ledger.tsv. Default images: gld = ~/g5logs/g181/emu/gld/{stock_gld,h7_gld} (head 20782dd9); gleng = ~/g5logs/g181/emu/j137/GLEngine_{stockcopy,rebuilt} (head 6a22a35c). Use --stock/--head for others (the ledger anchor must match: anchor_check refuses mismatched pairs).
Output (OUT/): table.tsv = row, verdict, trials, informative(stock-normal), diffs(DT), same_dt, rot_dt, rot_both_normal, blocks_hit, blocks_total, missing_blocks(addrs), guard hint; summary.txt = counts + spec md5 + command; raw.txt = emurun ROW lines.
Per-row verdict = EMU-CREDITABLE (all true-extent blocks hit, same-copy 0, rot ok) | COVERAGE-GAP (missing blocks listed) | ROT-WEAK | LOW-INFORMATIVE (<50 stock-normal trials: the spec does not get the row to run normally) | DIFF | UNSUPPORTED | UNINIT-DEP.
Emulator-hit specs -> hand to H for the native run (credit is per (row, spec md5))."""
import argparse, os, re, subprocess, sys, hashlib, time
EMU = os.path.dirname(os.path.abspath(__file__))
ap = argparse.ArgumentParser()
ap.add_argument('--spec', required=True); ap.add_argument('--ledger', required=True)
ap.add_argument('--corpus', default='gld', choices=['gld', 'gleng']); ap.add_argument('--rows'); ap.add_argument('--trials', type=int, default=100); ap.add_argument('--dis')
ap.add_argument('--jobs', type=int, default=12); ap.add_argument('--out', default='specdev_out'); ap.add_argument('--stock'); ap.add_argument('--head'); ap.add_argument('--env', default='')
ap.add_argument('--blocks-s', help='H true-extent stock blocks (b135 format: id<TAB>comma leaders, ids = ledger col 1): replaces the generated stock leaders; verdicts are then not DEV-ONLY')
a = ap.parse_args()
dflt = {'gld': (EMU + '/gld/stock_gld', EMU + '/gld/h7_gld', 'FLOATARGS NANCANON PROFILE_GRAPH ARENA_KB=160'),
        'gleng': (EMU + '/j137/GLEngine_stockcopy', EMU + '/j137/GLEngine_rebuilt', 'FLOATARGS PROFILE_GRAPH')}
stock = a.stock or dflt[a.corpus][0]; head = a.head or dflt[a.corpus][1]
os.makedirs(a.out, exist_ok=True)
rows = []
for l in open(a.ledger):
    p = l.rstrip('\n').split('\t')
    if l.startswith('#') or len(p) < 6: continue
    if a.rows and not re.search(a.rows, p[1]): continue
    rows.append(p)
led = os.path.join(a.out, 'ledger_sel.tsv')
with open(led, 'w') as f:
    for l in open(a.ledger):
        if l.startswith('#anchor'): f.write(l)
    for p in rows: f.write('\t'.join(p) + '\n')
# leaders (true-extent blocks) from both images
ls, lh = os.path.join(a.out, 'lead_s.tsv'), os.path.join(a.out, 'lead_h.tsv')
for p_ in (ls, lh):
    if os.path.exists(p_): os.remove(p_)
subprocess.check_call([sys.executable, EMU + '/mkleaders.py', led, stock, ls, '2']); subprocess.check_call([sys.executable, EMU + '/mkleaders.py', led, head, lh, '3'])
if a.blocks_s:
    B = {l.split('\t')[0]: l.rstrip('\n').split('\t')[1] for l in open(a.blocks_s) if '\t' in l}
    with open(ls, 'w') as f:
        for p in rows:
            L = B.get(p[0], '')
            f.write('gld\t%s\t%s\t%d\t%s\t%d\t\n' % (p[1], p[2], len(L.split(',')) if L else 0, L, len(L.split(',')) if L else 0))
env = dflt[a.corpus][2] + ' GRAPHSPEC=' + os.path.abspath(a.spec) + ' FPEXACT ' + a.env
cmd = [sys.executable, EMU + '/emurun.py', led, stock, head, str(a.trials), '--full', '--jobs', str(a.jobs), '--leaders-s', ls, '--leaders-h', lh, '--env', env, '--out', os.path.join(a.out, 'raw.txt')]
t0 = time.time(); subprocess.call(cmd, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
pat = re.compile(r'^ROW (\S+) (\S+) trials (\d+) inf (\d+) diffs (\d+) same_dt (\d+)/(\d+) rot_dt (\d+) rot_bn (\d+) stock_normal (\d+) ud (\d+) asu (\d+) unsup (\d+) cov_s (\d+)/(\d+) cov_all (\d+)/(\d+) cov_raw (\d+)/(\d+) cov_h (\d+)/(\d+) partner (\S+) uncov (\S*)')
DEV = bool(os.environ.get('GAPSIZE')) and not a.blocks_s
if DEV: open(os.path.join(a.out, 'DEV-ONLY.txt'), 'w').write('leaders built from next-symbol gaps (GAPSIZE): include padding/unowned neighbours; spec-development only, never credit. Credit uses H true-extent block lists (proof_extent_audit.py gate).\n')
cnt = {}; out = open(os.path.join(a.out, 'table.tsv'), 'w')
ff = {}
for l in open(os.path.join(a.out, 'raw.txt')):
    m_ = re.match(r'^FAULT (\S+) trial (\d+) pc_off (\S+) addr (\S+) insn (.*)$', l)
    if m_: ff[m_[1]] = 'trial %s pc_off %s addr %s: %s' % m_.groups()[1:]
out.write('row\tverdict\ttrials\tinformative\tdiffs\tsame_dt\trot_dt\trot_both_normal\tblocks_hit\tblocks_total\tmissing_blocks\tfirst_stock_fault\tnote\n')
for l in open(os.path.join(a.out, 'raw.txt')):
    m = pat.match(l)
    if not m: continue
    g = m.groups(); v = g[1]
    if DEV and v == 'EMU-CREDITABLE': v = 'DEV-ONLY-' + v   # GAPSIZE leaders are never credit evidence
    cnt[v] = cnt.get(v, 0) + 1
    note = ''
    if v == 'LOW-INFORMATIVE': note = 'stock runs normally in only %s/%s trials: spec does not satisfy the entry guards (arg shapes / ctx state)' % (g[3], g[2])
    if v == 'COVERAGE-GAP': note = 'missing leaders are behind guards on args/fields: see gld_gap_sources.tsv (F gap tool) for the compare source'
    if v == 'ROT-WEAK': note = 'rot partner gives too few both-normal DT trials: choose another partner'
    out.write('\t'.join([g[0], v, g[2], g[3], g[4], '%s/%s' % (g[5], g[6]), g[7], g[8], g[13], g[14], g[22], ff.get(g[0], ''), note]) + '\n')
out.close()
md5 = hashlib.md5(open(a.spec, 'rb').read()).hexdigest()
with open(os.path.join(a.out, 'summary.txt'), 'w') as f:
    if DEV: f.write('*** DEV-ONLY: GAPSIZE next-symbol leaders; not credit evidence ***\n')
    f.write('spec %s md5 %s\nrows %d trials %d elapsed %.0fs\n%s\ncmd %s\n' % (a.spec, md5, len(rows), a.trials, time.time() - t0, '\n'.join('%6d %s' % (n, v) for v, n in sorted(cnt.items(), key=lambda x: -x[1])), ' '.join(cmd)))
dis = a.dis or {'gld': os.path.expanduser('~/g5logs/g181/audit_dis/stock_gld.dis'), 'gleng': os.path.expanduser('~/g5logs/g181/audit_dis/stock_gleng_GLEngine.dis')}[a.corpus]
if os.path.exists(dis):
    with open(os.path.join(a.out, 'guards.tsv'), 'w') as gf: subprocess.call([sys.executable, EMU + '/gapguard.py', dis, os.path.join(a.out, 'raw.txt')], stdout=gf, stderr=subprocess.DEVNULL)
print(open(os.path.join(a.out, 'summary.txt')).read())
