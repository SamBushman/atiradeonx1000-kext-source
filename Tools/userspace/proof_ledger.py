#!/usr/bin/env python3
"""proof_ledger.py - one row per function of every rebuilt Userspace corpus, with an evidence-backed proof state, plus the scoreboard.

  proof_ledger.py [--repo DIR] [--refs REF[,REF...]] [--out Userspace/PROOF_LEDGER.tsv] [--scoreboard Userspace/PROOF_SCOREBOARD.md]

Master list: Userspace/<C>/ppc/ledger.tsv (stock address, size, name) for GLEngine, ATIRadeonX1000GLDriver, libGLProgrammability, ATIRadeonX1000GA,
ATIRadeonX1000VADriver, libGL.  Target image = the head images named in Userspace/proof_inputs/IMAGES.md.

STATES (only these; nothing is upgraded on inference - a function with no demonstrable evidence in a file is NO-EVIDENCE):
  PROVEN-STATIC          proof_static.py: same instruction words/registers/immediates/control flow/callee names, no data-address formation (static_class IDENT)
  PROVEN-SEMANTIC        proof_smt.py verdict EXACTLY 'EQUIVALENT' (z3 bounded symbolic equivalence of leaf, loop-free integer code incl. dead-callee-argument analysis) cross-checked by the unicorn oracle,
                         and the mutation control of that verdict class has no unexplained survivor (Userspace/proof_inputs/smt/README.md). Added Dec 15 on the coordinator's instruction.
  VERIFIED-DIFFERENTIAL  a differential run of THE HEAD IMAGE with: stock-copy control clean AND mismatch control differing on this function, zero unexplained DIFF,
                         AND block coverage recorded for this function (runs.tsv column cov). No coverage exists anywhere yet, so none can reach this state.
  DOCUMENTED-DEVIATION   listed in Userspace/DEVIATIONS.tsv with a TEST that is not MISSING
  INTEGRATION-COVERED    exercised by a whole-stack suite with a COVERAGE=1 twin (Userspace/proof_inputs/integration.tsv)
  TRACE-EQUIVALENT       NOT CLOSED (coordinator decides): F's unicorn trace-differential agrees on every trial incl. normal returns (Tools/userspace/proof_trace.py,
                         Userspace/proof_inputs/trace/); image column says 'head' (re-executed on the head image) or 'pre-head' (3c4e11b1 image, stale). Replaces NO-EVIDENCE/UNCOVERED and agreement-only NOT-ESTABLISHED (never an open DIFF or an evidence-stated 'not established').
  UNCOVERED              an evidence file says the stock-copy control differs for this row (the test cannot see a rebuilt defect there)
  NOT-ESTABLISHED        evidence exists but does not close it: an unclassified or open DIFF, an evidence line saying 'not established', or agreement in a run that has no
                         per-function control and no coverage
  NO-EVIDENCE            nothing in any ingested file

Extra columns (after notes): diff_evidence (NONE | AGREE-NOCOV | AGREE-CTL-NOCOV | DIFF), static_class, head_addr.
Evidence text is read from `git show REF:path` for each ref given (so other forks' branches are read, never checked out).
"""
import argparse, collections, csv, glob, json, os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

CORPORA = [('GLEngine', 'GLEngine'), ('GLDriver', 'ATIRadeonX1000GLDriver'), ('libGLProgrammability', 'libGLProgrammability'),
           ('GA', 'ATIRadeonX1000GA'), ('VA', 'ATIRadeonX1000VADriver'), ('libGL', 'libGL')]
MINTRIALS = 50     # DEFINITIONS.md: VERIFIED-DIFFERENTIAL needs >= 50 informative trials per row (coordinator, Dec 15)
SHORT = set()
EXCL = {}
NOCTL = {}
CTLPEND = {}   # controls_pending.tsv: corpus function note - closed only once controls on the SAME inputs pass; listed rows are demoted to COVERED-CONTROLS-PENDING
NOTES = {}
EXPLAINED = {}
def _load_explained(R):
    p = os.path.join(R, 'Userspace', 'proof_inputs', 'deviation_explained.tsv')
    if os.path.exists(p):
        for l in open(p):
            q = l.rstrip('\n').split('\t')
            if len(q) >= 4 and not l.startswith('#'): EXPLAINED[(q[0], q[1])] = q
def _load_notes(R):
    p = os.path.join(R, 'Userspace', 'proof_inputs', 'notes_extra.tsv')
    if os.path.exists(p):
        for l in open(p):
            q = l.rstrip('\n').split('\t')
            if len(q) >= 3 and not l.startswith('#'): NOTES[(q[0], q[1])] = q[2]
UNR = {}
def _load_unreached(R):
    p = os.path.join(R, 'Userspace', 'proof_inputs', 'unreached_not_run.tsv')
    if os.path.exists(p):
        for l in open(p):
            q = l.rstrip('\n').split('\t')
            if l.startswith('#') or len(q) < 7 or q[0] == 'notes_extra.tsv': continue
            UNR.setdefault((q[1], q[2]), []).append((q[0], q[3], q[4]))
def _unreached_note(k):
    v = UNR.get(k)
    if not v: return None
    blk = [x for x in v if x[0] == 'triage']
    parts = []
    if blk:
        c = collections.Counter(x[2] for x in blk)
        parts.append('%d uncovered blocks never executed (%s)' % (len(blk), '; '.join('%d %s' % (n, w) for w, n in c.most_common())))
    if any(x[0] != 'triage' for x in v): parts.append('function never entered by any test; the recorded reason is a claim, not a run')
    return 'UNREACHED-NOT-RUN: ' + ' + '.join(parts) + '. No block is accepted as dead/unreachable/artifact without being run (user directive Dec 18); not closed. Detail: Userspace/proof_inputs/unreached_not_run.tsv'
def _load_noctl(R):
    p = os.path.join(R, 'Userspace', 'proof_inputs', 'no_control_pair.tsv')
    if os.path.exists(p):
        for l in open(p):
            q = l.rstrip('\n').split('\t')
            if len(q) >= 3 and not l.startswith('#'): NOCTL[(q[0], q[1])] = q[2]
def _load_ctlpend(R):
    p = os.path.join(R, 'Userspace', 'proof_inputs', 'controls_pending.tsv')
    if os.path.exists(p):
        for l in open(p):
            q = l.rstrip('\n').split('\t')
            if len(q) >= 3 and not l.startswith('#'): CTLPEND[(q[0], q[1])] = q[2]
RELABEL = {}   # state_relabel.tsv: corpus function PROVEN-STATIC->PROVEN-SEMANTIC evidence note (lateral, within strict)
def _load_relabel(R):
    p = os.path.join(R, 'Userspace', 'proof_inputs', 'state_relabel.tsv')
    if os.path.exists(p):
        for l in open(p):
            q = l.rstrip('\n').split('\t')
            if len(q) >= 4 and not l.startswith('#'): RELABEL[(q[0], q[1])] = (q[2], q[3])
def _load_excl(R):
    p = os.path.join(R, 'Userspace', 'proof_inputs', 'excl_rows.tsv')
    if os.path.exists(p):
        for l in open(p):
            q = l.rstrip('\n').split('\t')
            if len(q) >= 5: EXCL[(q[0], q[1])] = q
def _load_short(R):
    # SHORT = rows with code beyond the ledger size whose coverage has NOT yet been taken over the true-extent map (extent_rerun/short_pending.tsv: corpus, addr). After a true-extent rerun is ingested the
    # coverage table row is replaced; a row whose true-extent leader set equals the ledger-size leader set needs no rerun (the tail is straight-line code of the last block).
    p = os.path.join(R, 'Userspace', 'proof_inputs', 'extent_rerun', 'short_pending.tsv')
    if os.path.exists(p):
        for l in open(p):
            q = l.rstrip('\n').split('\t')
            if len(q) >= 2 and not l.startswith('#'): SHORT.add((q[0], int(q[1], 16)))
SIMTIER = {}
SPECCL = {}
DIRN = {}
STALE = {}
SUPPRUN = set()
_sp = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'Userspace', 'proof_inputs', 'supplementary_runs.tsv')
if os.path.exists(_sp):
    for _l in open(_sp):
        if not _l.startswith('#') and _l.strip(): SUPPRUN.add(_l.split('\t')[0])
RMU = {}

CURHEADS = {}
CURPI = [None]
PREVHEAD = {}   # corpus -> (previous head md5, set of functions changed since it): runs on the previous head count as current for functions NOT in the set (head_prev.tsv, Dec 20)
_LEGS_PROVEN = [None]
def _legs_gate(d):
    """None while proof_inputs/legs_proven.tsv does not exist (gate not yet activated); else legenv.legs_status(run dir)."""
    import legenv
    pf = os.path.join(CURPI[0], 'legs_proven.tsv')
    if not os.path.exists(pf): return None
    if _LEGS_PROVEN[0] is None: _LEGS_PROVEN[0] = legenv.load_proven(pf)
    sa = os.path.join(CURPI[0], 'evidence', 'run_specs')   # per-run archived spec.txt (spec md5 gate, Dec 20; coordinator: compare to the archived copy, not the authoring dir)
    return legenv.legs_status(d, _LEGS_PROVEN[0], None, sa if os.path.isdir(sa) else None)
_PROV = [None]
def _prov_gate(ledger):
    """None while evidence/run_specs/LEDGER_INDEX.tsv does not exist; else True when runs/<ledger> md5 == the archived md5, False if the run is unindexed or the md5 differs."""
    import hashlib
    pf = os.path.join(CURPI[0], 'evidence', 'run_specs', 'LEDGER_INDEX.tsv')
    if not os.path.exists(pf): return None
    if _PROV[0] is None:
        _PROV[0] = {}
        for _l in open(pf):
            q = _l.rstrip('\n').split('\t')
            if _l.startswith('#') or len(q) < 5: continue
            _PROV[0][q[3]] = q[4]
    key = 'runs/' + ledger
    if key not in _PROV[0]: return False
    fp = os.path.join(CURPI[0], key)
    try: return hashlib.md5(open(fp, 'rb').read()).hexdigest() == _PROV[0][key]
    except OSError: return False
def run_cur_ok(corpus, ledger, nm=None):
    """True when the run's evidence dir records an image_md5 equal to the CURRENT head md5 of the corpus (current_heads.tsv), a stock md5, head.rc 0 and an addrchk with 0 mismatches.
    The md5 is the run's own recorded gate file (written by gleng_pt*.sh), never hand-entered. PROOF_CHG_EXEMPT=0 disables."""
    if os.environ.get('PROOF_CHG_EXEMPT') == '0': return False
    cur = CURHEADS.get(corpus)
    if not cur: return False
    d = os.path.join(CURPI[0], 'runs', os.path.dirname(ledger))
    try:
        im = open(os.path.join(d, 'image_md5.txt')).read().strip()
        sm = open(os.path.join(d, 'stock_md5.txt')).read().strip()
        rc = open(os.path.join(d, 'head.rc')).read().strip()
        ac = open(os.path.join(d, 'addrchk.txt')).read()
    except OSError:
        return False
    _pv0 = _prov_gate(ledger)
    if _pv0 is not None and not _pv0: return False   # provenance gate (coordinator Dec 20): the run ledger md5 must equal the archived copy in evidence/run_specs/LEDGER_INDEX.tsv; unindexed runs are refused
    _lg = _legs_gate(d)
    if _lg is not None and _lg[0] != 'ok': return False   # leg-env gate (Dec 20): head/same/rot legs must have run identical trial inputs
    _pv = PREVHEAD.get(corpus)
    _md5ok = (im == cur) or (_pv is not None and im == _pv[0] and nm is not None and nm not in _pv[1])
    return _md5ok and len(sm) == 32 and rc == '0' and ' 0 mismatch' in ac.split('\n')[0]
CHG2 = set()      # GLEngine functions changed between 3b8fd502 (g11_ runs) and the current head 3e00644a (b12a5097)
CHG = set()      # GLEngine functions whose instruction stream differs between the old head and 11fe9981 (G, image_stream_diff): nothing proved on the old head counts for them
IMG2 = {}
EXCT = {}
def _load_dir(R):
    p = os.path.join(R, 'Userspace', 'proof_inputs', 'directed_notes.tsv')
    if os.path.exists(p):
        for l in open(p):
            q = l.rstrip('\n').split('\t')
            if len(q) >= 3 and not l.startswith('#'): DIRN[(q[0], q[1])] = (DIRN[(q[0], q[1])] + ' | ' if (q[0], q[1]) in DIRN else '') + q[2]
def _load_two(R, fn, dst):
    p = os.path.join(R, 'Userspace', 'proof_inputs', fn)
    if os.path.exists(p):
        for l in open(p):
            q = l.rstrip('\n').split('\t')
            if len(q) >= 3 and not l.startswith('#'): dst[(q[0], q[1])] = q[2]
CLOSED = ('PROVEN-STATIC', 'PROVEN-SEMANTIC', 'VERIFIED-DIFFERENTIAL', 'DOCUMENTED-DEVIATION', 'INTEGRATION-COVERED')
STATES = CLOSED + ('COVERED-CONTROL-TRIAL-EXCLUDED', 'COVERED-CONTROLS-PENDING', 'DEVIATION-TESTED', 'DEVIATION-PARTIAL', 'PROVEN-STATIC-UNREFERENCED', 'ISOLATION-TESTED-HOLE', 'ARGUMENT-DOMAIN-RESTRICTED', 'D38-PENDING', 'DEREF-HOLD', 'CARRIED-WITH-OWNER', 'FAULT-PATH-TESTED', 'CONSTANT-FOLDED-UNREACHABLE', 'FORCED-ARM-DATA-POKE', 'RETURN-UNCOMPARED-NO-CONSUMER', 'COVERED-LOW-TRIALS', 'COVERED-SHORT-EXTENT', 'TRACE-EQUIVALENT', 'UNCOVERED', 'NOT-ESTABLISHED', 'NO-EVIDENCE')


def git(repo, *a):
    return subprocess.run(['git', '-C', repo] + list(a), capture_output=True, text=True, errors='replace').stdout


def read_tsv(path):
    return [ln.rstrip('\n').split('\t') for ln in open(path, errors='replace') if ln.strip() and not ln.startswith('#')]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--repo', default=os.getcwd())
    ap.add_argument('--refs', default='')
    ap.add_argument('--out', default='Userspace/PROOF_LEDGER.tsv')
    ap.add_argument('--scoreboard', default='Userspace/PROOF_SCOREBOARD.md')
    a = ap.parse_args()
    R = a.repo
    _load_short(R)
    _load_excl(R); _load_ctlpend(R)
    _load_noctl(R)
    _load_notes(R); _load_unreached(R)
    _load_explained(R); _load_two(R, 'simulated_tier.tsv', SIMTIER); _load_two(R, 'control_trial_excluded.tsv', EXCT); _load_two(R, 'spec_closures.tsv', SPECCL); _load_dir(R); _load_two(R, 'image_stale.tsv', STALE); _load_relabel(R); _load_two(R, 'run_mode_unverified.tsv', RMU); _load_two(R, 'image_d230.tsv', IMG2)
    _cp = os.path.join(R, 'Userspace', 'proof_inputs', 'gleng_changed_11fe9981.txt')
    if os.path.exists(_cp): CHG.update(x.strip() for x in open(_cp) if x.strip())
    _cp2 = os.path.join(R, 'Userspace', 'proof_inputs', 'gleng_changed_3b8fd502_to_3e00644a.txt')
    if os.path.exists(_cp2): CHG2.update(x.strip() for x in open(_cp2) if x.strip())
    U = os.path.join(R, 'Userspace')
    PI = os.path.join(U, 'proof_inputs')
    CURPI[0] = PI
    _ch = os.path.join(PI, 'current_heads.tsv')
    if os.path.exists(_ch):
        for _l in open(_ch):
            _q = _l.rstrip('\n').split('\t')
            if len(_q) >= 2 and not _l.startswith('#'): CURHEADS[_q[0]] = _q[1]
    _hp = os.path.join(PI, 'head_prev.tsv')
    if os.path.exists(_hp):
        for _l in open(_hp):
            _q = _l.rstrip('\n').split('\t')
            if len(_q) >= 3 and not _l.startswith('#'):
                PREVHEAD[_q[0]] = (_q[1], set(x.strip() for x in open(os.path.join(PI, _q[2])) if x.strip()))
    MISPAIR = {}
    # ---- head identity (Dec 18, issue #353): optional inputs; absent files change nothing.
    #  head_identity.tsv : corpus  current_head_md5  legacy_run_head_md5   (legacy = head the on_head=yes runs were done on)
    #  run_heads.tsv     : run_id  head_md5                                (per-run override)
    #  head_stream_diff.tsv : corpus old_md5 new_md5 function changed(0|1) (G image_stream_diff; only pairs listed here are decided)
    CURHEAD = {}; LEGACY = {}; RUNHEAD = {}; SDIFF = {}
    PTC = set()
    FAS = {}
    _fp = os.path.join(PI, 'forced_arm_stock_only.tsv')
    if os.path.exists(_fp):
        for _l in open(_fp):
            _q = _l.rstrip('\n').split('\t')
            if _l.startswith('#') or len(_q) < 4: continue
            FAS[(_q[0], _q[1])] = (int(_q[2]), _q[3])
    SUPR = {}
    _sp = os.path.join(PI, 'superseded_runs.tsv')
    if os.path.exists(_sp):
        for _l in open(_sp):
            _q = _l.rstrip('\n').split('\t')
            if _l.startswith('#') or len(_q) < 4: continue
            SUPR[(_q[0], _q[1], _q[2])] = _q[3]
    LOWD = {}   # coordinator ruling Dec 28: every gate threshold counts DISTINCT trial ids (two modes with identical args = one trial); (corpus, function, run) whose distinct counts fall below a gate: run credit refused -> COVERED-LOW-TRIALS unless another run closes the row (low_distinct_runs.tsv, made by h7/distinct_audit.py)
    _ld = os.path.join(PI, 'low_distinct_runs.tsv')
    if os.path.exists(_ld):
        for _l in open(_ld):
            _q = _l.rstrip('\n').split('\t')
            if _l.startswith('#') or len(_q) < 4: continue
            LOWD[(_q[0], _q[1], _q[2])] = _q[3]
    _pp = os.path.join(PI, 'gleng_per_trial_credit.tsv')
    if os.path.exists(_pp):
        for _l in open(_pp):
            _q = _l.rstrip('\n').split('\t')
            if _l.startswith('#') or len(_q) < 2: continue
            PTC.add((_q[0], _q[1]))
    for _n, _f in (('head_identity.tsv', lambda q: (CURHEAD.__setitem__(q[0], q[1]), LEGACY.__setitem__(q[0], q[2] if len(q) > 2 else q[1]))),
                   ('run_heads.tsv', lambda q: RUNHEAD.__setitem__(q[0], q[1])),
                   ('head_stream_diff.tsv', lambda q: SDIFF.__setitem__((q[0], q[1], q[2], q[3]), q[4]))):
        _pp = os.path.join(PI, _n)
        if os.path.exists(_pp):
            for _l in open(_pp):
                _q = _l.rstrip('\n').split('\t')
                if len(_q) >= 2 and not _l.startswith('#'):
                    try: _f(_q)
                    except IndexError: pass
    _mp = os.path.join(PI, 'pairing_mispairs.tsv')
    if os.path.exists(_mp):
        for _l in open(_mp):
            _q = _l.rstrip('\n').split('\t')
            if len(_q) >= 3 and not _q[0].startswith('#'): MISPAIR[(_q[0], _q[1])] = _q[2]

    # ---- extent gate (Dec 16 audit): every master row must have an entry in extent_all.tsv (written by proof_extent.py --all-out over EVERY code section); there is no fallback to the ledger size
    EXTALL = {}
    _pa = os.path.join(PI, 'extent_all.tsv')
    if not os.path.exists(_pa): sys.exit('proof_ledger: %s missing: run Tools/userspace/proof_extent.py --all-out (no ledger-size fallback)' % _pa)
    for l in open(_pa):
        q = l.rstrip('\n').split('\t')
        if not l.startswith('#') and len(q) >= 6: EXTALL[(q[0], int(q[1], 16))] = q[5]
    _miss = []
    for key, d in CORPORA:
        for p in read_tsv(os.path.join(U, d, 'ppc', 'ledger.tsv')):
            if (key, int(p[0], 16)) not in EXTALL: _miss.append('%s %s %s' % (key, p[0], p[2]))
    if _miss: sys.exit('proof_ledger: %d master rows have NO extent entry (first: %s): regenerate extent_all.tsv; refusing the ledger-size fallback' % (len(_miss), _miss[0]))
    # ---- master list
    fn = collections.OrderedDict()            # (corpus,name) -> dict
    byname = collections.defaultdict(list)
    for key, d in CORPORA:
        for p in read_tsv(os.path.join(U, d, 'ppc', 'ledger.tsv')):
            k = (key, p[2])
            if k in fn:                       # duplicate names inside one corpus: keep the first, count the rest
                fn[k]['dups'] += 1
                continue
            fn[k] = dict(corpus=key, name=p[2], addr=p[0], size=p[1], shape='?', static='-', head='-', state='NO-EVIDENCE', evid=[], ctl=[], notes=[],
                         diffev='NONE', tags=set(), dups=0, runs=[], smt='-', cov=None)
            byname[p[2]].append(key)
    # ---- extra rows (coordinator Dec 20): unowned __text holes (G evidence_324/head3xx7/unowned_text) added as master rows; NO-EVIDENCE until tested
    _er = os.path.join(PI, 'extra_rows.tsv')
    if os.path.exists(_er):
        for p in read_tsv(_er):
            k = (p[0], p[3])
            if k in fn: continue
            fn[k] = dict(corpus=p[0], name=p[3], addr=p[1], size=p[2], shape='?', static='-', head='-', state='NO-EVIDENCE', evid=[], ctl=[], notes=['extra row (unowned text hole): ' + p[4]],
                         diffev='NONE', tags=set(), dups=0, runs=[], smt='-', cov=None)
            byname[p[3]].append(p[0])

    # ---- static tier
    for key, _ in CORPORA:
        sp = os.path.join(PI, 'static', key + '.tsv')
        if not os.path.exists(sp):
            continue
        for p in read_tsv(sp):
            f = fn.get((key, p[1]))
            if f is None:
                continue
            f['shape'], f['static'], f['head'] = p[6], p[7], p[4]
            if p[7] == 'IDENT' and key == 'GLEngine' and p[1] in CHG:
                f['notes'].append('static IDENT was against the old head; function CHANGED on 11fe9981: not counted'); continue
            if p[7] == 'IDENT':
                f['tags'].add('PROVEN-STATIC')
                f['evid'].append('Userspace/proof_inputs/static/%s.tsv' % key)
                f['notes'].append('static IDENT: same words/regs/imms/control flow/callees (proof_static.py; positive+mutation control: Userspace/proof_inputs/static/CONTROLS.md)')

    # ---- IDENT-NOP-ELIDED sub-class (coordinator ruling Dec 29 ~08:00; G static14_dec29 nopelide9.py): bodies word-identical after removing 0x60000000 nops and re-indexing internal branches; PROVEN-STATIC sub-class, counted separately
    NOPEL = {}
    _ne = os.path.join(PI, 'ident_nop_elided.tsv')
    if os.path.exists(_ne):
        for l in open(_ne):
            q = l.rstrip('\n').split('\t')
            if l.startswith('#') or len(q) < 4: continue
            f = fn.get((q[0], q[1]))
            if f is None: sys.exit('proof_ledger: ident_nop_elided.tsv %s %s: no such row' % (q[0], q[1]))
            if f['state'] not in ('NOT-ESTABLISHED', 'NO-EVIDENCE') or f['tags']: sys.exit('proof_ledger: ident_nop_elided.tsv %s %s already %s / tags %s (double count refused)' % (q[0], q[1], f['state'], sorted(f['tags'])))
            if not os.path.exists(os.path.join(R, q[2])): sys.exit('proof_ledger: ident_nop_elided.tsv evidence file %s missing' % q[2])
            NOPEL[(q[0], q[1])] = q[3]
            f['tags'].add('PROVEN-STATIC'); f['static'] = 'IDENT-NOP-ELIDED'; f['evid'].append(q[2])
            f['notes'].append('static IDENT-NOP-ELIDED (coordinator ruling Dec 29; G nopelide9.py, evidence %s): stock and head words equal after removing every 0x60000000 nop and re-indexing internal branches (%s); no PC-relative arithmetic, no reference into the body interior from outside, no inline data after the body; per-row mutation controls (bit flip detected; branch retarget detected where the row has an internal branch). Sub-class of PROVEN-STATIC, separately counted' % (q[2], q[3]))
    # ---- IDENT-HINT-COMM sub-class (coordinator ruling Dec 29; G diff175_dec29 hintcomm.py): bodies identical except branch hint bits or rA<->rB of commutative integer ops; PROVEN-STATIC sub-class, counted separately
    HINTC = {}
    _hc0 = os.path.join(PI, 'ident_hint_comm.tsv')
    if os.path.exists(_hc0):
        for l in open(_hc0):
            q = l.rstrip('\n').split('\t')
            if l.startswith('#') or len(q) < 4: continue
            f = fn.get((q[0], q[1]))
            if f is None: sys.exit('proof_ledger: ident_hint_comm.tsv %s %s: no such row' % (q[0], q[1]))
            if f['state'] not in ('NOT-ESTABLISHED', 'NO-EVIDENCE') or f['tags']: sys.exit('proof_ledger: ident_hint_comm.tsv %s %s already %s / tags %s (double count refused)' % (q[0], q[1], f['state'], sorted(f['tags'])))
            if not os.path.exists(os.path.join(R, q[2])): sys.exit('proof_ledger: ident_hint_comm.tsv evidence file %s missing' % q[2])
            HINTC[(q[0], q[1])] = q[3]
            f['tags'].add('PROVEN-STATIC'); f['static'] = 'IDENT-HINT-COMM'; f['evid'].append(q[2])
            f['notes'].append('static IDENT-HINT-COMM (coordinator ruling Dec 29; G hintcomm.py, evidence %s): stock and head words identical except %s; allowed set: branch hint (y) bit of a conditional bc, or rA<->rB swap of a commutative add/and/or/xor/nor/mullw with identical Rc/OE; mutation controls per row. Sub-class of PROVEN-STATIC, separately counted; closure per callee where the row has calls' % (q[2], q[3]))
    # ---- semantic tier pilot (proof_smt.py): recorded as a column + scoreboard section, NOT counted as closed (not one of the agreed states)
    smt = {}
    sd = os.path.join(PI, 'smt')
    if os.path.isdir(sd):
        for fnm in sorted(os.listdir(sd)):
            if fnm.endswith('.tsv'):
                for p in read_tsv(os.path.join(sd, fnm)):
                    if len(p) >= 3:
                        smt[(p[0], p[1])] = p[2]
    trc = {}
    tf = os.path.join(PI, 'trace', 'trace_rows.tsv')
    if os.path.exists(tf):
        for p in read_tsv(tf):
            if len(p) >= 3 and not p[0].startswith('#'):
                if (p[0], p[1]) not in trc or p[2] == 'head':
                    trc[(p[0], p[1])] = p[2]
    for k, v in smt.items():
        if k in fn:
            fn[k]['smt'] = v
            if v == 'EQUIVALENT' and k[0] == 'GLEngine' and k[1] in CHG: continue
            if v == 'EQUIVALENT':
                fn[k]['tags'].add('PROVEN-SEMANTIC')
                fn[k]['evid'].append('Userspace/proof_inputs/smt/%s.tsv' % k[0])
                fn[k]['notes'].append('SMT strict EQUIVALENT (+ unicorn oracle 300 trials)')

    # ---- run ingestion (manifest = Userspace/proof_inputs/runs.tsv)
    DDU = {}
    _dp = os.path.join(PI, 'documented_deviation_unobservable.tsv')   # coordinator Dec 19: rows whose rebuilt code differs by design in an unobservable way (GLDriver EH pads, #356): DEVIATION-TESTED (inclusive line only), never strict
    if os.path.exists(_dp):
        for l in open(_dp):
            q = l.rstrip('\n').split('\t')
            if len(q) >= 3 and not q[0].startswith('#'): DDU[(q[0], q[1])] = q[2]
    FPT = {}
    _fq = os.path.join(PI, 'fault_path_tested.tsv')   # coordinator Dec 19: FAULT-PATH-TESTED, inclusive line only, never strict (blocks after the fault are unvisited).
    # Columns (coordinator ruling Dec 19, relaxed): corpus function run_id stock_pc head_pc fault_addr stock_insn head_insn stock_base_value head_base_value args_same(yes) samecopy_zero(yes) unvisited_stock_leaders(hex,comma) why_normal_path_impossible head_lo head_hi other_regs_note
    # Required equal: fault ADDRESS, decoded faulting instruction (opcode, base reg, displacement) and the VALUE of its base register, same args/spec inputs; other registers are only listed in the note.
    # Checks (coordinator Dec 19): stock_pc inside the row's OWN stock extent (ledger size if extent class OK, else gap_to_next from extent_all.tsv); head_lo == head_pairing address and head_pc in [head_lo, head_hi);
    # unvisited list non-empty and a subset of the stock block leaders inside the row's extent (evidence/cu354/blocks_*.tsv; glprog only), and not ALL leaders visited-equivalent (a row with none unvisited is a normal closure).
    if os.path.exists(_fq):
        _ext = {}
        for l in open(os.path.join(PI, 'extent_all.tsv')):
            q = l.rstrip('\n').split('\t')
            if not l.startswith('#') and len(q) >= 6: _ext[(q[0], q[2])] = (int(q[1], 16), int(q[3]), int(q[4]), q[5])
        _lead = set()
        for _bn in ('blocks_imp.tsv', 'blocks_ctx.tsv', 'blocks_rz.tsv', 'blocks_ctx_initializeSymbolTable_true_extent82.tsv'):
            _bp = os.path.join(PI, 'evidence', 'cu354', _bn)
            if os.path.exists(_bp):
                for l in open(_bp):
                    q = l.rstrip('\n').split('\t')
                    if len(q) >= 2: _lead.update(int(x, 16) for x in q[1].split(',') if x)
        _hpa = {}
        for l in open(os.path.join(PI, 'head_pairing.tsv')):
            q = l.rstrip('\n').split('\t')
            if not l.startswith('#') and len(q) >= 4 and q[3].strip(): _hpa[(q[0], q[1])] = int(q[3], 16)
        def _bad(q, why): sys.exit('proof_ledger: fault_path_tested.tsv row %s %s rejected: %s' % (q[0], q[1], why))
        for l in open(_fq):
            q = l.rstrip('\n').split('\t')
            if l.startswith('#') or len(q) < 2: continue
            if len(q) < 17 or any(not x.strip() for x in q[:17]) or q[10].strip().lower() != 'yes' or q[11].strip().lower() != 'yes':
                _bad(q, 'missing field (stock_pc, head_pc, address, registers, identical distribution=yes, same-copy 0 differ=yes, unvisited blocks, reason, head_lo, head_hi)')
            e = _ext.get((q[0], q[1]))
            if e is None: _bad(q, 'no extent_all.tsv row for the function')
            lo = e[0]; hi = lo + (e[1] if e[3] == 'OK' else e[2])
            spc = int(q[3], 16); hpc = int(q[4], 16); hl = int(q[14], 16); hh = int(q[15], 16)
            if not (lo <= spc < hi): _bad(q, 'stock fault pc %#x outside the function extent [%#x,%#x): a fault in a callee is another row\'s evidence' % (spc, lo, hi))
            if _hpa.get((q[0], q[1])) != hl: _bad(q, 'head_lo %#x differs from head_pairing address' % hl)
            if not (hl <= hpc < hh): _bad(q, 'head fault pc %#x outside the head function range [%#x,%#x)' % (hpc, hl, hh))
            _im = [re.match(r'\s*(\w+)\s+\w+\s*,\s*(-?(?:0x)?[0-9a-fA-F]+)\(\s*(r\d+)\s*\)', q[i]) for i in (6, 7)]
            if not all(_im): _bad(q, 'faulting instruction must be a load/store of the form op rD,disp(rA)')
            _const = len(q) > 17 and q[17].strip().startswith('const-address:')   # coordinator Dec 19: documented exception, both faulting insns are loads from a statically constant address (decode shown in col 18); same address, same class, same spec/inputs, same unvisited list
            if _const:
                if not q[7].strip() or not q[17].strip()[14:].strip(): _bad(q, 'const-address exception needs the decode evidence for both sides')
            else:
                if (_im[0].group(1), int(_im[0].group(2), 0), _im[0].group(3)) != (_im[1].group(1), int(_im[1].group(2), 0), _im[1].group(3)): _bad(q, 'decoded faulting instruction differs (opcode, displacement, base register): stock %s vs head %s' % (q[6], q[7]))
                if int(q[8], 0) != int(q[9], 0): _bad(q, 'base register value differs: stock %s vs head %s' % (q[8], q[9]))
            unv = {int(x, 16) for x in q[12].split(',') if x.strip()}
            row_leads = {x for x in _lead if lo <= x < hi}
            if not unv: _bad(q, 'unvisited block list is empty: that is a normal closure, not fault-path')
            if not row_leads: _bad(q, 'no block-leader list available for this function (glprog evidence/cu354 only)')
            if not unv <= row_leads: _bad(q, 'unvisited blocks not in the row block list: %s' % ','.join('%x' % x for x in sorted(unv - row_leads)))
            FPT[(q[0], q[1])] = 'FAULT-PATH-TESTED: both images fault identically: stock pc %s / head pc %s, address %s, registers %s (run %s); %d unvisited stock blocks of %d: %s; normal path impossible because: %s' % (q[3], q[4], q[5], '%s | %s base %s; other regs: %s%s' % (q[6], q[7], q[8], q[16], ('; codegen difference for constant address (' + q[17].strip()[14:].strip() + ')') if _const else ''), q[2], len(unv), len(row_leads), q[12], q[13])
    CFU = {}
    _cf = os.path.join(PI, 'constant_folded_unreachable.tsv')   # coordinator Dec 19: constant-folded unreachable arms (static, read-only data): inclusive line only, never strict. columns: corpus function evidence_file note
    if os.path.exists(_cf):
        for l in open(_cf):
            q = l.rstrip('\n').split('\t')
            if l.startswith('#') or len(q) < 4: continue
            if not os.path.exists(os.path.join(R, q[2])): sys.exit('proof_ledger: constant_folded_unreachable.tsv %s %s: evidence file %s missing' % (q[0], q[1], q[2]))
            CFU[(q[0], q[1])] = 'CONSTANT-FOLDED-UNREACHABLE (static, read-only data; inclusive line only): %s [evidence %s]' % (q[3], q[2])
    # H Dec 29 (coordinator): typed-v head-scan gate ON. G table (wr_table.py 8b50a0d8, md5 pinned): verdict per strict typed-v row. A strict row credited only by typed v/'-' run ledgers with exact2 need '-'
    # stays strict-clean only when its verdict is VOID-BOTH; HEAD-WRITES rows listed in typed_v_head_writes_demoted.tsv are demoted to NO-EVIDENCE (RUC pending); every other non-VOID-BOTH row is disclosed as typed-v head-unverified.
    # H Dec 29 (coordinator): G older-image audit (commit d11d103e0), md5 pinned; credits on pre-head images verified against head bodies
    OLDAUD = {}; OLDCON = []; _oad = os.path.join(PI, 'evidence', 'older_image_audit_dec29')
    if os.path.exists(os.path.join(_oad, 'old_vs_head_audit.tsv')):
        import hashlib as _h3
        for _fn_, _md in (('old_vs_head_audit.tsv', '4f57ee43527afec8dbd07897914ec3ac'), ('old_vs_head_const.tsv', 'e2976d28bfe2a77a48870c470565a580'), ('README.md', 'a4c73e1222c518cc7b768ed59b29cf42'), ('provstatic_vs_stock_head.tsv', '9e1007813d39cd7d204f2cb4c26b2429')):
            if _h3.md5(open(os.path.join(_oad, _fn_), 'rb').read()).hexdigest() != _md: sys.exit('proof_ledger: older_image_audit_dec29/%s md5 differs from the pinned %s' % (_fn_, _md[:8]))
        for _l in open(os.path.join(_oad, 'old_vs_head_audit.tsv')):
            _q = _l.rstrip('\n').split('\t')
            if _q[0] != 'corpus' and len(_q) >= 10: OLDAUD[(_q[0], _q[1], _q[4])] = (_q[5], _q[9])
        for _l in open(os.path.join(_oad, 'old_vs_head_const.tsv')):
            _q = _l.rstrip('\n').split('\t')
            if _q[0] != 'corpus' and len(_q) >= 8: OLDCON.append((_q[2], int(_q[5]), int(_q[7])))
    TVT = {}; TVDEM = {}
    _tp = os.path.join(PI, 'typed_v_head_scan_table.tsv'); _tm = os.path.join(PI, 'typed_v_head_scan_table.md5')
    if os.path.exists(_tp):
        import hashlib
        _pin = open(_tm).read().split()[0] if os.path.exists(_tm) else ''
        if hashlib.md5(open(_tp, 'rb').read()).hexdigest() != _pin: sys.exit('proof_ledger: typed_v_head_scan_table.tsv md5 does not match the pin in typed_v_head_scan_table.md5')
        for _l in open(_tp):
            _q = _l.rstrip('\n').split('\t')
            if _l.startswith('corpus') or len(_q) < 11: continue
            TVT[(_q[0], _q[1])] = (_q[3], _q[10], _q[15] if len(_q) > 15 else '')
    _cp = os.path.join(PI, 'typed_v_head_scan_closure.tsv'); _cm = os.path.join(PI, 'typed_v_head_scan_closure.md5')   # G closure verdicts (Dec 29) supersede the first table for the 39 non-VOID-BOTH need-'-' rows
    if os.path.exists(_cp):
        import hashlib
        _pin2 = open(_cm).read().split()[0] if os.path.exists(_cm) else ''
        if hashlib.md5(open(_cp, 'rb').read()).hexdigest() != _pin2: sys.exit('proof_ledger: typed_v_head_scan_closure.tsv md5 does not match the pin in typed_v_head_scan_closure.md5')
        for _l in open(_cp):
            _q = _l.rstrip('\n').split('\t')
            if _l.startswith('corpus') or len(_q) < 8: continue
            TVT[(_q[0], _q[1])] = ('-', _q[7], _q[8] if len(_q) > 8 else '')
    _dp2 = os.path.join(PI, 'typed_v_head_writes_demoted.tsv')
    if os.path.exists(_dp2):
        for _l in open(_dp2):
            _q = _l.rstrip('\n').split('\t')
            if not _l.startswith('#') and len(_q) >= 4: TVDEM[(_q[0], _q[1])] = 'typed-v head-write demotion (coordinator ruling Dec 29): strict credit rested on typed v/- run ledgers that never compared r3; G head-scan verdict HEAD-WRITES/HEAD-DEFINES (typed_v_head_scan_table.tsv md5 35b01779, closure typed_v_head_scan_closure.tsv md5 c9d3b122), head r3 write/define at %s [%s]; needs the RUC route (native typed-i DT, typed-v numeric-only, CFG consumer audit)' % (_q[2], _q[3][-120:])
    # ---- head-address audit (coordinator Dec 29; G head_addr_audit_dec29 commit 90c21334a, ha_all.tsv md5 35b0b527): a strict/RUC row whose ledger head address is not a verified entry of the head of record
    # (G verdict not OK-*) is accepted only with a row in head_addr_resolution.tsv; REALIGN-FAIL rows (credit rests only on runs on an older head image whose function cannot be found uniquely in the head of record) are demoted to NO-EVIDENCE.
    import hashlib as _hl
    HAV = {}; HARR = {}
    _hap = os.path.join(PI, 'evidence', 'head_addr_audit_dec29', 'ha_all.tsv')
    if os.path.exists(_hap):
        if _hl.md5(open(_hap, 'rb').read()).hexdigest() != '35b0b52762e3371e9568ba4793d34556': sys.exit('proof_ledger: head_addr_audit_dec29/ha_all.tsv md5 differs from the pinned 35b0b527')
        for _l in open(_hap):
            _q = _l.rstrip('\n').split('\t')
            if len(_q) >= 8 and not _q[0].startswith('corpus'): HAV[(_q[0], _q[1])] = _q[7]
    _hrp = os.path.join(PI, 'head_addr_resolution.tsv')
    if os.path.exists(_hrp):
        for _l in open(_hrp):
            _q = _l.rstrip('\n').split('\t')
            if not _l.startswith('#') and len(_q) >= 5: HARR[(_q[0], _q[1])] = (_q[2], _q[3], _q[4])
    HACOPY = {}
    _hcp = os.path.join(PI, 'typed_v_head_copy_ok.tsv')
    if os.path.exists(_hcp):
        for _l in open(_hcp):
            _q = _l.rstrip('\n').split('\t')
            if not _l.startswith('#') and len(_q) >= 3: HACOPY[(_q[0], _q[1])] = _q[2]
    RUC = {}; RUCCLS = {}
    PUB = {}   # coordinator ruling Dec 28 (dead blocks): corpus, function, block addr(s) comma list, evidence_ref (G static proof + independent H re-verification + stock-dead), note
    _pb = os.path.join(PI, 'proven_unreachable_blocks.tsv')
    if os.path.exists(_pb):
        for l in open(_pb):
            q = l.rstrip('\n').split('\t')
            if l.startswith('#') or len(q) < 5: continue
            if not os.path.exists(os.path.join(R, q[3])): sys.exit('proof_ledger: proven_unreachable_blocks.tsv %s %s: evidence file %s missing' % (q[0], q[1], q[3]))
            PUB[(q[0], q[1])] = (len([x for x in q[2].split(',') if x]), q[2], q[3], q[4])
    _rc = os.path.join(PI, 'return_uncompared_no_consumer.tsv')   # coordinator Dec 27: stock exits via tail b/bctr, credit run typed v/- (r3 not compared), G consumer audit finds no reader of r3: inclusive line only, never strict. columns: corpus function evidence_file class
    if os.path.exists(_rc):
        for l in open(_rc):
            q = l.rstrip('\n').split('\t')
            if l.startswith('#') or len(q) < 4: continue
            if not os.path.exists(os.path.join(R, q[2])): sys.exit('proof_ledger: return_uncompared_no_consumer.tsv %s %s: evidence file %s missing' % (q[0], q[1], q[2]))
            RUCCLS[(q[0], q[1])] = q[3]
            RUC[(q[0], q[1])] = 'RETURN-UNCOMPARED-NO-CONSUMER (credit run typed v/-: r3 not compared; G consumer audit class %s: no reader of r3; inclusive line only, never strict) [evidence %s]' % (q[3], q[2])
    NUMONLY = {}   # coordinator ruling Dec 28 (DrawRange): (corpus, function, run_id) -> note. A typed-v run of a row whose exact2 need is i/d is accepted ONLY as the numeric credit that lets the row route to RETURN-UNCOMPARED-NO-CONSUMER (inclusive). It can never make a row strict: see the final-state rule and the assertion after state assignment.
    _nf = os.environ.get('PROOF_NUMONLY_FILE') or os.path.join(PI, 'ruc_numeric_only.tsv')
    if os.path.exists(_nf) and not os.environ.get('PROOF_NUMONLY_OFF'):
        for l in open(_nf):
            q = l.rstrip('\n').split('\t')
            if l.startswith('#') or len(q) < 4: continue
            NUMONLY[(q[0], q[1], q[2])] = q[3]
    RLEFT = {}
    _rl = os.path.join(PI, 'return_leftover_to_ruc.tsv')
    if os.path.exists(_rl):
        for l in open(_rl):
            q = l.rstrip('\n').split('\t')
            if l.startswith('#') or len(q) < 4: continue
            RLEFT[(q[0], q[1])] = 'RETURN-UNCOMPARED-NO-CONSUMER (strict credit rested on runs typed v/- that compare no defined register; G retclass %s: r3/f1 is a leftover/passthrough; inclusive line only, never strict) [evidence %s]' % (q[3], q[2])
    FAD = {}
    _fd = os.path.join(PI, 'forced_arm_rows.tsv')   # coordinator Dec 19: closure that needs forced-arm data pokes (same poke on both images, sc control 0) gets its OWN inclusive line, never strict. columns: corpus function evidence_file note
    if os.path.exists(_fd):
        for l in open(_fd):
            q = l.rstrip('\n').split('\t')
            if l.startswith('#') or len(q) < 4: continue
            if not os.path.exists(os.path.join(R, q[2])): sys.exit('proof_ledger: forced_arm_rows.tsv %s %s: evidence file %s missing' % (q[0], q[1], q[2]))
            FAD[(q[0], q[1])] = 'FORCED-ARM-DATA-POKE (closure would need data pokes; inclusive line only, never strict): %s [evidence %s]' % (q[3], q[2])
    FOA = {}
    _fp = os.path.join(PI, 'fault_order_only_accepted.tsv')   # coordinator Dec 18: fault-order-only DIFF accepted case by case (corpus, function, run_id, proof)
    if os.path.exists(_fp):
        for q in read_tsv(_fp):
            if len(q) >= 4 and not q[0].startswith('#'): FOA[(q[0], q[1], q[2])] = q[3]
    # coordinator Dec 19 uniform rule: a leader that exists only as the fall-through of a PIC `bcl 20,31,.+4` pair (bcl_fallthrough_leaders.tsv, from Tools/userspace/bcl_leaders.py over the STOCK images) cannot be skipped
    # once the block holding the bcl ran, and the coverage logger never logs it. It is credited WITHIN the same run's coverage row, when no other uncovered leader of the function lies below it.
    BCL = set()
    _bp = os.path.join(PI, 'bcl_fallthrough_leaders.tsv')
    if os.path.exists(_bp):
        for l in open(_bp):
            q = l.rstrip('\n').split('\t')
            if not l.startswith('#') and len(q) >= 3: BCL.add((q[0], int(q[1], 16)))
    NBCL = [0]
    def _bcl_credit(corpus, a0, nc):
        un = [x for x in nc[2].split(',') if x and x != '-']
        try: base = int(a0, 16)
        except ValueError: return nc
        keep = list(un); cred = []
        for x in sorted(un, key=lambda v: int(v, 16)):
            try: xv = int(x, 16)
            except ValueError: continue
            if (corpus, xv) in BCL and not any(int(y, 16) < xv for y in keep if y != x and re.fullmatch(r'[0-9a-f]+', y)):
                keep.remove(x); cred.append(x)
        if not cred: return nc
        NBCL[0] += 1
        return (nc[0], nc[1] + len(cred), ','.join(keep) or '-', nc[3])
    LEDGER_LAYOUTS = collections.Counter()
    RUNRET = {}
    import ret_gate
    GRANDRUNS = set()
    _gp = os.path.join(PI, 'ret_gate_grandfathered_runs.tsv')
    if os.path.exists(_gp):
        GRANDRUNS = {l.rstrip('\n') for l in open(_gp) if not l.startswith('#') and l.strip()}
    def ledger_ret(x, run_id):
        """ret type of a run-ledger row, mapped by layout (self-test, coordinator Dec 28): layouts are
        A: 7 cols  id name stock head size args ret      (ret in v/i/d/-)
        B: 8 cols  id name stock head size args ret ctx  (ret in v/i/d/-; trailing col = ctx/rot spec such as '-' or '0:4884')
        C: 7 cols  id name stock head size args ctx      (col 6 is a ctx spec like '4:80'; no ret column -> '-')
        any other layout aborts the run (never guess a column)."""
        n = len(x)
        if n in (7, 8) and x[6] in ('v', 'i', 'd', '-'):
            LEDGER_LAYOUTS['A(7 cols, ret=col7)' if n == 7 else 'B(8 cols, ret=col7, trailing ctx col)'] += 1
            return x[6]
        if n == 7 and re.fullmatch(r'\d+:[0-9a-fA-F]+(,\d+:[0-9a-fA-F]+)*', x[6]):
            LEDGER_LAYOUTS['C(7 cols, col7 is a ctx spec, no ret column)'] += 1
            return '-'
        sys.exit('proof_ledger: ledger layout self-test FAILED: run %s row %s has %d columns and col7 %r: cannot map the ret column by layout' % (run_id, x[:2], n, x[6] if n > 6 else None))
    RETNEED = {}
    RETREFUSED = []
    SIGREFUSED = []
    _rn = os.path.join(PI, 'evidence', 'ret_type_audit_dec19', 'ret_need.tsv')
    if os.path.exists(_rn):
        for ln in open(_rn):
            q = ln.rstrip('\n').split('\t')
            if len(q) >= 7 and not q[0].startswith('#'): RETNEED[(q[0], q[1])] = q[6]
    runs_path = os.path.join(PI, 'runs.tsv')
    if os.path.exists(runs_path):
        rows = [ln.rstrip('\n').split('\t') for ln in open(runs_path) if ln.strip() and not ln.startswith('#')]
        for r in rows:
            (run_id, corpus, ledger, first, count, kind, sfun, sdiff, diffkey, diffsrc, on_head, ctl_slice, cov, ref, note) = r[:15]
            run_trials = int(r[17]) if len(r) > 17 and r[17].isdigit() else 0
            # rot-pairing gate (coordinator Dec 19): a run whose rot control came from a SEPARATE run (rot partners, vaga_rt2/3, rp*) needs <run>_rot_pairing.txt (pairchk.py output, first line '... 0 unpaired'): same row id/name/stock addr/sig/ret as the head ledger and same trial count, or it credits nothing
            if re.match(r'^(vaga_rt[23]_|gleng_rp)', run_id) or os.path.exists(os.path.join(PI, 'runs', os.path.dirname(ledger), 'partners.tsv')):
                _pf = os.path.join(PI, 'runs', os.path.dirname(ledger), run_id + '_rot_pairing.txt')
                try: _ok = ' 0 unpaired' in open(_pf).read().split('\n')[0]
                except OSError: _ok = False
                if not _ok:
                    print('REFUSED (rot ledger not proven paired with head ledger): ' + run_id, file=sys.stderr)
                    continue
            lrows = read_tsv(os.path.join(PI, 'runs', ledger))
            lrows = [x for x in lrows if len(x) > 1]
            first, count = int(first), int(count)
            sl = lrows[first:first + count] if count > 0 else lrows[first:]
            names = [x[1] for x in sl]
            # ret-type ingest check (coordinator Dec 19): a ledger row typed v where the stock audit (ret_need.tsv) says r3/f1 is defined cannot credit
            retref = set()
            _dr = globals().get('_DASHREF')
            if _dr is None:
                _dr = set(); _dp = os.path.join(PI, 'return_dash_refuse.tsv')
                if os.path.exists(_dp):
                    for _l in open(_dp):
                        _q = _l.rstrip('\n').split('\t')
                        if not _l.startswith('#') and len(_q) >= 2: _dr.add((_q[0], _q[1]))
                globals()['_DASHREF'] = _dr
            for x in sl:
                nd = RETNEED.get((corpus, x[1]))
                _rt = ledger_ret(x, run_id)   # ret column mapped by layout (self-test)
                RUNRET.setdefault((corpus, x[1]), {})[run_id] = _rt   # H Dec 29: per-row ret type of every run ledger (strict typed-v enumeration, coordinator)
                if ret_gate.refuse(nd, _rt, run_id, GRANDRUNS, (corpus, x[1]) in _dr):   # coordinator Dec 29: NEW runs accepted typed v/'-' only when exact2 says stock does not define r3/f1 (Tools/userspace/ret_gate.py); old runs keep the old rule; reverse check (Dec 20) typed i where stock returns a double in f1
                    retref.add(x[1])
            if retref:
                RETREFUSED.append((run_id, corpus, sorted(retref)))
            # signature ingest gate (coordinator Dec 20, fork H sigdecl.py): a ledger row whose pc does not type a corpus-declared float/double parameter as f/d cannot credit (the harness fed integer words where the function reads FP registers)
            sigref = set(); sigref_f = set(); sigref_d = {}   # H Dec 28 (coordinator): each gate keeps its own cause so the refusal note names the gate that fired
            if not os.environ.get('PROOF_SIGCHECK_OFF'):
                import sigdecl
                _dd = sigdecl.decl_sigs(R, corpus); _lv = sigdecl.livein(R, corpus)
                for x in sl:
                    if len(x) >= 6 and sigdecl.sig_mismatch(_dd.get(x[1], ''), x[5], _lv.get(x[1]), x[1]):
                        sigref.add(x[1]); sigref_f.add(x[1])
            # deref gate (coordinator Dec 20): stock dereferences an argument position >= 1 that the run ledger types i/n/d/f (not p): harness passes a random integer (n: never an arena address), so the run does not exercise the code past the deref
            if not os.environ.get('PROOF_DEREFCHECK_OFF'):
                if not hasattr(sys.modules[__name__], '_DEREFPOS'):
                    try: globals()['_DEREFPOS'] = json.load(open(os.path.join(PI, 'evidence', 'deref_positions_dec20.json')))
                    except OSError: globals()['_DEREFPOS'] = {}
                _dp2 = _DEREFPOS.get(corpus, {})
                _dx = set()   # coordinator Dec 20 (G withdrew the VOID verdicts): rows RESTORED from native per-trial evidence are exempt from the deref ingest gate (deref_restore.tsv)
                _dxf = os.path.join(PI, 'deref_restore.tsv')
                if os.path.exists(_dxf):
                    for _l in open(_dxf):
                        _q = _l.rstrip('\n').split('\t')
                        if len(_q) >= 2 and not _l.startswith('#'): _dx.add((_q[0], _q[1]))
                for x in sl:
                    if len(x) >= 6 and (corpus, x[1]) not in _dx and x[1] in _dp2 and any(i < len(x[5]) and x[5][i] in 'inf' + 'd' for i in _dp2[x[1]]):
                        sigref.add(x[1]); sigref_d[x[1]] = [(i, x[5][i]) for i in _dp2[x[1]] if i < len(x[5]) and x[5][i] in 'inf' + 'd']
            if sigref:
                SIGREFUSED.append((run_id, corpus, sorted(sigref)))
            diffs = set()
            uninf = set()
            for ln in open(os.path.join(PI, 'runs', diffsrc)):
                q = ln.rstrip('\n').split('\t')
                if len(q) >= 3 and q[0] == 'DIFF' and q[1] == diffkey:
                    diffs.add(q[2])
                if len(q) >= 3 and q[0] == 'UNINF' and q[1] == diffkey:
                    uninf.add(q[2])
            ok_count = (len(names) == int(sfun))
            rotd = None
            if len(r) > 15 and r[15] != '-':
                ck = r[16] if len(r) > 16 else ''
                rotd = {q.split('\t')[2].rstrip('\n') for q in open(os.path.join(PI, 'runs', r[15])) if q.startswith('DIFF\tctl_rot\t') or (ck and q.startswith('ROTDIFF\t%s\t' % ck))}
                sameD = {q.split('\t')[2].rstrip('\n') for q in open(os.path.join(PI, 'runs', r[15])) if q.startswith('DIFF\tctl_same\t') or (ck and q.startswith('SAMEDIFF\t%s\t' % ck))}
            covd = {}
            if cov != 'none':
                for q in read_tsv(os.path.join(PI, 'runs', cov)):
                    covd[q[1]] = q
            cs = None
            if ctl_slice != '-':
                cs = tuple(int(x) for x in ctl_slice.split(':'))     # first:count positions within the ledger slice list
            for pos, nm in enumerate(names):
                f = fn.get((corpus, nm))
                if f is None:
                    continue
                if nm in sigref:
                    _m = []
                    if nm in sigref_f: _m.append('ledger pc does not type a declared float/double parameter of the corpus declaration (sigdecl.py gate, coordinator Dec 20)')
                    if nm in sigref_d: _m.append('pc types a dereferenced position as %s (deref gate, coordinator Dec 20; deref_positions_dec20.json): %s, retype to p' % ('/'.join(sorted({c for _i, c in sigref_d[nm]})), ', '.join('position %d is %s' % (_i, c) for _i, c in sigref_d[nm])))
                    f['notes'].append('run %s: %s: run row NOT credited (retype the pc and rerun)' % (run_id, '; '.join(_m)))
                    continue
                if nm in retref and (corpus, nm, run_id) in NUMONLY:
                    f.setdefault('numonly_runs', set()).add(run_id); f['notes'].append('run %s: typed-v NUMERIC-ONLY run recorded (ruc_numeric_only.tsv: %s): NOT credited, can never make a row strict; only satisfies the NUMONLY requirement of a return_uncompared_no_consumer.tsv entry' % (run_id, NUMONLY[(corpus, nm, run_id)]))
                    continue
                elif nm in retref and not os.environ.get('PROOF_RETCHECK_OFF'):
                    f['notes'].append('run %s: ledger row typed v but the stock audit (ret_need.tsv) says r3/f1 is defined: run row NOT credited (retype and rerun)' % run_id)
                    continue
                if (corpus, nm) in MISPAIR:
                    f['notes'].append('run %s: head pairing found WRONG (pairing_mispairs.tsv: %s); run evidence not credited' % (run_id, MISPAIR[(corpus, nm)])); continue
                if on_head.startswith('provisional'):
                    f['notes'].append('run %s: %s - not credited until the rerun' % (run_id, on_head))
                    continue
                if on_head != 'yes':
                    f['notes'].append('run %s on a different image: not counted' % run_id)
                    continue
                if corpus == 'GLEngine' and CHG and run_cur_ok(corpus, ledger, nm):
                    f['curexempt'] = True   # run executed on the CURRENT head image (own recorded image_md5 + stock md5 + head.rc 0 + addrchk 0 mismatch): CHG/CHG2 do not apply (coordinator Dec 19)
                elif corpus == 'GLEngine' and CHG and ((not run_id.startswith('g11_') and nm in CHG) or (run_id.startswith('g11_') and nm in CHG2)):
                    f['notes'].append('run %s was on the old GLEngine head; function CHANGED on 11fe9981: not counted' % run_id)
                    continue
                if run_id.startswith('g11_'): f['g11'] = True
                if not ok_count:
                    f['notes'].append('run %s: slice has %d rows but the summary says %s functions: membership not credited' % (run_id, len(names), sfun))
                    continue
                if run_id not in SUPPRUN: f.setdefault('evh', set()).add(RUNHEAD.get(run_id, LEGACY.get(corpus, '?')))   # coordinator Dec 29: supplementary native runs (supplementary_runs.tsv) never relabel head_status of a word-identical/SMT-proved row
                if rotd is not None and nm in sameD and nm not in diffs:
                    f['tags'].add('UNCOVERED')
                    f['notes'].append('run %s: stock differs from its own byte copy on this row (control-limited): the test cannot see a rebuilt defect here' % run_id)
                    f['evid'].append(ref)
                if (corpus, nm, run_id) in LOWD:
                    f['notes'].append('run %s: distinct-trial gate not met (%s): run credit refused, COVERED-LOW-TRIALS pending a higher-trial rerun' % (run_id, LOWD[(corpus, nm, run_id)])); f['evid'].append(ref)
                    f['tags'].add('COVERED-LOW-TRIALS')
                    continue
                if (corpus, nm, run_id) in SUPR:
                    f['notes'].append('run %s superseded: %s' % (run_id, SUPR[(corpus, nm, run_id)])); f['evid'].append(ref)
                    continue
                if nm in diffs and (corpus, nm, run_id) in FOA:
                    f['runs'].append((run_id, 'AGREE-CTL')); f['foa'] = True
                    f['notes'].append('run %s: DIFF accepted as FAULT-ORDER-ONLY (fault_order_only_accepted.tsv): %s' % (run_id, FOA[(corpus, nm, run_id)]))
                elif nm in diffs:
                    f['runs'].append((run_id, 'DIFF'))
                elif nm in uninf:
                    f['runs'].append((run_id, 'UNINF'))
                else:
                    inctl = cs is not None and cs[0] <= (first + pos) < cs[0] + cs[1] and (rotd is None or (nm in rotd and nm not in sameD))
                    f['runs'].append((run_id, 'AGREE-CTL' if inctl else 'AGREE'))
                    f['trials'] = max(f.get('trials', 0), run_trials)
                f['evid'].append(ref)
                if kind == 'hand' and 'hand-typed row' not in f['notes']:
                    f['notes'].append('hand-typed row (signature iiiiiiii->i, not generator-made)')
                if nm in covd:
                    q = covd[nm]
                    nc = (int(q[2]), int(q[3]), q[4], q[5]); oc = f.get('cov')
                    nc = _bcl_credit(corpus, q[0], nc)
                    f.setdefault('covruns', []).append((run_id, RUNHEAD.get(run_id, LEGACY.get(corpus, '?')), nc[0], frozenset(x for x in nc[2].split(',') if x and x != '-')))   # per-run coverage kept for the md5-matched audit (coordinator Dec 19)
                    if oc and oc[0] == nc[0]:           # same block map: a block counts as hit when ANY run hit it
                        uo = set(oc[2].split(',')) - {'-'}; un = set(nc[2].split(',')) - {'-'}; u = uo & un
                        nc = (nc[0], nc[0] - len(u), ','.join(sorted(u)) or '-', nc[3])
                    elif oc and oc[1] / max(oc[0], 1) > nc[1] / max(nc[0], 1) and not (nc[0] > oc[0]):
                        nc = oc
                    f['cov'] = nc

    # ---- evidence-text tags (UNCOVERED / not established) from the given refs and the working tree
    names_ok = {n for (c, n) in fn if len(n) >= 6}
    amb = {n for n in names_ok if len(set(byname[n])) > 1}
    tagsrc = []
    refs = [x for x in a.refs.split(',') if x]
    for ref in refs:
        for path in git(R, 'ls-tree', '-r', '--name-only', ref, '--', 'Userspace', 'Tests/evidence').split():
            if path.endswith('.md') and 'EVIDENCE' in path.upper() or '/evidence_' in path and path.endswith('.md'):
                tagsrc.append((ref, path))
    TOK = re.compile(r'`([^`]+)`')
    ID = re.compile(r'[A-Za-z_][A-Za-z0-9_]{5,}')
    nunk = 0
    for ref, path in sorted(set(tagsrc)):
        txt = git(R, 'show', '%s:%s' % (ref, path))
        for i, ln in enumerate(txt.splitlines(), 1):
            low = ln.lower()
            tag = 'UNCOVERED' if ('uncovered' in low or 'control-limited' in low) else ('NOT-ESTABLISHED' if 'not established' in low else None)
            if not tag:
                continue
            for tk in TOK.findall(ln):
                for nm in ID.findall(tk):
                    if nm in amb or nm not in names_ok:
                        continue
                    f = fn.get((byname[nm][0], nm))
                    if f is not None:
                        f['tags'].add(tag)
                        f['evid'].append('%s:%s:%d' % (ref.replace('origin/', ''), path, i))
                        nunk += 1

    # ---- deviations register (filled by fork G): Userspace/DEVIATIONS.tsv  function<TAB>corpus<TAB>test<TAB>status
    CWO = {}
    _cp = os.path.join(PI, 'carried_with_owner.tsv')
    if os.path.exists(_cp):
        for _p in read_tsv(_cp):
            if len(_p) >= 4: CWO[(_p[0], _p[1])] = (_p[2], _p[3])
    NEROWS = {}
    _np = os.path.join(PI, 'not_established_rows.tsv')
    if os.path.exists(_np):
        for _p in read_tsv(_np):
            if len(_p) >= 3: NEROWS[(_p[0], _p[1])] = _p[2]
    D38P = {}   # coordinator Dec 20: rows with a real DT whose signature is rebuilt r3 = stock r3 + 0x7574 (D38 class): held outside strict AND inclusive until G's eligibility tool classifies them
    _dp = os.path.join(PI, 'd38_pending.tsv')
    if os.path.exists(_dp):
        for _p in read_tsv(_dp):
            if len(_p) >= 3: D38P[(_p[0], _p[1])] = _p[2]
    D38EV = {}
    D38E = {}   # D38-ELIGIBLE by G's d38_r3class.py + criterion 4 verified from the row's own head leg: DEVIATION-TESTED, inclusive line only
    _de = os.path.join(PI, 'd38_eligible.tsv')
    if os.path.exists(_de):
        for _p in read_tsv(_de):
            if len(_p) >= 3: D38E[(_p[0], _p[1])] = _p[2]
            if len(_p) >= 4 and _p[3]: D38EV[(_p[0], _p[1])] = _p[3]   # optional per-row evidence file (replaces the generic d38_decode_193.tsv citation)
    D42E = {}   # coordinator Dec 28: D42-class (stock-origin stack-fill dependence, rebuilt reproduces): DEVIATION-TESTED, inclusive only. columns: corpus function note evidence_file
    _d42 = os.path.join(PI, 'd42_eligible.tsv')
    if os.path.exists(_d42):
        for _p in read_tsv(_d42):
            if len(_p) >= 4: D42E[(_p[0], _p[1])] = (_p[2], _p[3])
    D21C = {}   # coordinator Dec 20: native-test deviation credit (inclusive only) for a row whose own coverage condition is met
    _dc = os.path.join(PI, 'd21_credit.tsv')
    if os.path.exists(_dc):
        for _p in read_tsv(_dc):
            if len(_p) >= 3: D21C[(_p[0], _p[1])] = _p[2]
    DERH = {}   # coordinator Dec 20: stock dereferences an arg the run ledger types non-pointer; held outside strict and inclusive pending G fact check
    _dh = os.path.join(PI, 'deref_hold.tsv')
    if os.path.exists(_dh):
        for _p in read_tsv(_dh):
            if len(_p) >= 3: DERH[(_p[0], _p[1])] = _p[2]
    ADR = {}   # coordinator Dec 20 (G, #394): stock out-of-bounds read, argument domain restricted at every direct stock call site; own non-strict line
    _ar = os.path.join(PI, 'arg_domain_restricted.tsv')
    if os.path.exists(_ar):
        for _p in read_tsv(_ar):
            if len(_p) >= 3: ADR[(_p[0], _p[1])] = _p[2]
    ISOH = {}
    _ip = os.path.join(PI, 'isolation_tested_holes.tsv')
    if os.path.exists(_ip):
        for _p in read_tsv(_ip):
            if len(_p) >= 3: ISOH[(_p[0], _p[1])] = _p[2]
    UNREF = {}   # coordinator Dec 20: unreferenced code proved identical statically only
    _up = os.path.join(PI, 'unreferenced_static.tsv')
    if os.path.exists(_up):
        for _p in read_tsv(_up):
            if len(_p) >= 3: UNREF[(_p[0], _p[1])] = _p[2]
    PARTIAL = {}   # coordinator Dec 20: deviation tests that observe only the rebuilt side: own state DEVIATION-PARTIAL, excluded from strict+DT headline and DT counts
    _pp = os.path.join(PI, 'deviations_partial.tsv')
    if os.path.exists(_pp):
        for _p in read_tsv(_pp):
            if len(_p) >= 4: PARTIAL[(_p[1], _p[0])] = _p[3]
    dev = os.path.join(PI, 'deviations_credited.tsv')      # rows credited by fork H after checking the register on origin/g324-fix-lAddToTree (full register snapshot: deviations_register_g324_snapshot.tsv)
    ndev = 0
    if os.path.exists(dev):
        for p in read_tsv(dev):
            if len(p) >= 3 and p[2].strip() and p[2].strip().upper() != 'MISSING':
                f = fn.get((p[1], p[0]))
                if f is not None:
                    f['tags'].add('DOCUMENTED-DEVIATION'); f['evid'].append('Userspace/proof_inputs/deviations_credited.tsv'); f['ctl'].append(p[2].split(';')[0]); f['evid'].extend(x for x in p[2].split(';') if x.startswith('Userspace/')); f['notes'].append(('ENTRY-LEVEL EVIDENCE (dev_g summary maps the D-entry, no per-function test): ' if 'dev_g/SUMMARY' in p[2] else '') + (p[3] if len(p) > 3 else '')); ndev += 1

    # ---- why-not-in-ledger reasons (proof_reasons.py output) -> notes and UNCOVERED for stock-only toolchain code
    TOOLCH = re.compile(r'(cxa_atexit|check_cxa|find_atexit|get_globals|_island|pic_jump|dyld_stub_binding|dyld_func_lookup|keymgr|^_?(save|rest)[fg]\d+|add_routine|our_atexit|__stub_getrealaddr|_strcmp_stub)')
    rdir = os.path.join(PI, 'reasons')
    nreason = 0
    if os.path.isdir(rdir):
        for fnm in sorted(os.listdir(rdir)):
            for p in read_tsv(os.path.join(rdir, fnm)):
                f = fn.get((p[0], p[1]))
                if f is None or p[4] == 'yes':
                    continue
                kind = p[6]
                if TOOLCH.search(p[1]) and (f['static'] == 'NO-HEAD' or re.search(r'^_?(save|rest)[fg]\d+|dyld_stub_binding_helper|dyld_func_lookup', p[1])):
                    f['tags'].add('UNCOVERED')
                    f['notes'].append('linker/toolchain code (%s): stock-only (no counterpart symbol) or register-save millicode / dyld stub with a non-standard calling convention; no generic run is meaningful (%s)' % (p[1], kind))
                    f['evid'].append('Userspace/proof_inputs/reasons/%s.tsv' % p[0])
                    f['ctl'].append('n/a')
                    nreason += 1
                elif kind.startswith('ELIGIBLE-NOT-IN-LEDGER'):
                    f['notes'].append('generator gap: %s by fnfuzz_gen rules, absent from every ledger' % kind)
                elif kind.startswith('EXCLUDED'):
                    f['notes'].append('excluded by generator: %s' % p[5])

    # ---- decide states
    for f in fn.values():
        runs = f['runs']
        if runs:
            if any(s == 'DIFF' for _, s in runs):
                f['diffev'] = 'DIFF'
            elif all(s == 'UNINF' for _, s in runs):
                f['diffev'] = 'UNINFORMATIVE'
            elif any(s == 'AGREE-CTL' for _, s in runs):
                f['diffev'] = 'AGREE-CTL-NOCOV'
            else:
                f['diffev'] = 'AGREE-NOCOV'
            f['notes'].append('runs: ' + ','.join('%s=%s' % x for x in runs))
        t = f['tags']
        c = f['cov']
        if f['diffev'] == 'AGREE-CTL-NOCOV' and c and c[0] > 0 and c[0] == c[1] and 'INDIRECT' not in c[3] and f.get('trials', 0) < MINTRIALS:
            t.add('COVERED-LOW-TRIALS')
            f['evid'].append('Userspace/proof_inputs/runs/GLEngine_head/cov_coverage.tsv')
            f['notes'].append('control pair + 0 DIFF + %d/%d blocks hit, but only %d trials/row (< %d): COVERED-LOW-TRIALS, rerun needed' % (c[1], c[0], f.get('trials', 0), MINTRIALS))
        elif f['diffev'] == 'AGREE-CTL-NOCOV' and c and c[0] > 0 and c[0] == c[1] and 'INDIRECT' not in c[3]:
            t.add('VERIFIED-DIFFERENTIAL')
            f['evid'].append('Userspace/proof_inputs/runs/GLEngine_head/cov_coverage.tsv')
            f['notes'].append('control pair + 0 DIFF + %d/%d blocks hit' % (c[1], c[0]))
        elif c and f['diffev'] in ('AGREE-CTL-NOCOV', 'AGREE-NOCOV'):
            f['notes'].append('blocks hit %d/%d%s; uncovered: %s' % (c[1], c[0], ' (INDIRECT)' if 'INDIRECT' in c[3] else '', c[2][:200]))
        devtag = 'DOCUMENTED-DEVIATION' in t
        t.discard('DOCUMENTED-DEVIATION')
        st = None
        for s in CLOSED:
            if s in t:
                st = s
                break
        if st is None:
            if 'COVERED-LOW-TRIALS' in t:
                st = 'COVERED-LOW-TRIALS'
            elif 'UNCOVERED' in t:
                st = 'UNCOVERED'
            elif 'NOT-ESTABLISHED' in t or f['diffev'] in ('DIFF', 'AGREE-NOCOV', 'AGREE-CTL-NOCOV', 'UNINFORMATIVE'):
                st = 'NOT-ESTABLISHED'
                if f['diffev'] == 'DIFF' and 'NOT-ESTABLISHED' not in t:
                    f['notes'].append('DIFF in a head-image run with no classification found in the ingested evidence')
                if f['diffev'] in ('AGREE-NOCOV', 'AGREE-CTL-NOCOV') and 'NOT-ESTABLISHED' not in t:
                    f['notes'].append('agreement only: no block coverage, no per-function control proof, uninformative trials not separated')
            else:
                st = 'NO-EVIDENCE'
        if devtag:
            kk = (f['corpus'], f['name'])
            if st in ('PROVEN-STATIC', 'PROVEN-SEMANTIC', 'VERIFIED-DIFFERENTIAL'):
                f['notes'].append('deviation test PASS on head (entry notes) AND the rest of the function is established (%s); the differential shows 0 DIFF, i.e. the fuzz does not exercise the deviation' % st)
            elif kk in EXPLAINED:
                st = 'DOCUMENTED-DEVIATION'; f['notes'].append('deviation test PASS AND every DIFF explained by the deviation: ' + EXPLAINED[kk][2]); f['evid'].extend(x for x in EXPLAINED[kk][3].split(';') if x)
            else:
                f['notes'].append('DEVIATION-TESTED: the deviation test passes, but no differential/static evidence for the non-deviated part (was %s)' % st)
                st = 'DEVIATION-TESTED'
        if (f['corpus'], f['name']) in D38P:
            if (f['corpus'], f['name']) in D38E:
                f['notes'].append('DEVIATION-TESTED (D38, inclusive only): ' + D38E[(f['corpus'], f['name'])]); f['evid'].append(D38EV.get((f['corpus'], f['name']), 'Userspace/proof_inputs/evidence/d38_g_dec20/d38_decode_193.tsv')); st = 'DEVIATION-TESTED'
            else:
              f['notes'].append('D38-PENDING (coordinator Dec 20): ' + D38P[(f['corpus'], f['name'])] + (' [was %s]' % st)); f['evid'].append('Userspace/proof_inputs/d38_pending.tsv'); st = 'D38-PENDING'
        if (f['corpus'], f['name']) in D42E:
            f['notes'].append('DEVIATION-TESTED (D42, inclusive only): ' + D42E[(f['corpus'], f['name'])][0]); f['evid'].append(D42E[(f['corpus'], f['name'])][1]); st = 'DEVIATION-TESTED'
        if (f['corpus'], f['name']) in DERH and st != 'D38-PENDING':
            f['notes'].append('DEREF-HOLD (G withdrew the VOID verdicts, coordinator Dec 20; native per-trial evidence does not restore it, j143 pending): ' + DERH[(f['corpus'], f['name'])] + (' [was %s]' % st)); f['evid'].append('Userspace/proof_inputs/evidence/deref_restore_dec20/README.md'); st = 'DEREF-HOLD'
        if (f['corpus'], f['name']) in D21C and st not in CLOSED:
            f['notes'].append('DEVIATION-TESTED (D21, inclusive only): ' + D21C[(f['corpus'], f['name'])]); f['evid'].append('Userspace/proof_inputs/evidence/d21_native_dec20/README.md'); st = 'DEVIATION-TESTED'
        if (f['corpus'], f['name']) in PARTIAL and st not in CLOSED and st != 'D38-PENDING':
            f['notes'].append('DEVIATION-PARTIAL (coordinator Dec 20): ' + PARTIAL[(f['corpus'], f['name'])]); f['evid'].append('Userspace/proof_inputs/deviations_partial.tsv'); st = 'DEVIATION-PARTIAL'
        if (f['corpus'], f['name']) in ADR and st not in CLOSED and st != 'D38-PENDING':
            f['notes'].append('ARGUMENT-DOMAIN-RESTRICTED (stock OOB; own non-strict line): ' + ADR[(f['corpus'], f['name'])]); f['evid'].append('Userspace/proof_inputs/arg_domain_restricted.tsv'); st = 'ARGUMENT-DOMAIN-RESTRICTED'
        if (f['corpus'], f['name']) in ISOH and st not in CLOSED and st != 'D38-PENDING':
            f['notes'].append('ISOLATION-TESTED-HOLE (coordinator Dec 20): ' + ISOH[(f['corpus'], f['name'])]); f['evid'].append('Userspace/proof_inputs/isolation_tested_holes.tsv'); st = 'ISOLATION-TESTED-HOLE'
        elif (f['corpus'], f['name']) in UNREF and st not in CLOSED:
            f['notes'].append('PROVEN-STATIC-UNREFERENCED (coordinator Dec 20): word-for-word displacement-normalised identical to head3xx7, but no caller reaches it; own line, not strict, not in the headline until run in isolation stock vs rebuilt: ' + UNREF[(f['corpus'], f['name'])]); f['evid'].append('Userspace/proof_inputs/unreferenced_static.tsv'); st = 'PROVEN-STATIC-UNREFERENCED'
        if (f['corpus'], f['name']) in NEROWS and st == 'NO-EVIDENCE':
            f['notes'].append('NOT-ESTABLISHED: ' + NEROWS[(f['corpus'], f['name'])]); f['evid'].append('Userspace/proof_inputs/not_established_rows.tsv'); st = 'NOT-ESTABLISHED'
        for _k, _v in CWO.items():
            if _v[0] == f['name'] and _k[0] == f['corpus']: f['notes'].append('static support for reachable chunk ' + _k[1] + ': ' + _v[1])
        if (f['corpus'], f['name']) in CWO and st == 'NO-EVIDENCE':
            f['notes'].append('CARRIED-WITH-OWNER (' + CWO[(f['corpus'], f['name'])][0] + '): ' + CWO[(f['corpus'], f['name'])][1]); f['evid'].append('Userspace/proof_inputs/carried_with_owner.tsv'); st = 'CARRIED-WITH-OWNER'
        f['trace'] = trc.get((f['corpus'], f['name']), '-')
        if f['trace'] == 'head' and (st in ('NO-EVIDENCE', 'UNCOVERED') or (st == 'NOT-ESTABLISHED' and f['diffev'] != 'DIFF' and 'NOT-ESTABLISHED' not in t)):
            f['notes'].append('was %s; unicorn trace-differential agrees (%s image): not closed' % (st, f['trace']))
            f['evid'].append('Userspace/proof_inputs/trace/trace_rows.tsv')
            st = 'TRACE-EQUIVALENT'
        if st == 'VERIFIED-DIFFERENTIAL' and (f['corpus'], int(f['addr'], 16)) in SHORT:
            f['notes'].append('ledger size %s < stock gap to next symbol: code reachable beyond the ledger extent (extent_reach.tsv); coverage/block map did not include it: COVERED-SHORT-EXTENT until rerun with the true extent' % f['size'])
            st = 'COVERED-SHORT-EXTENT'
        if st == 'VERIFIED-DIFFERENTIAL' and (f['corpus'], f['name']) in NOCTL:
            f['notes'].append(NOCTL[(f['corpus'], f['name'])]); st = 'NOT-ESTABLISHED'
        if (f['corpus'], f['name']) in SIMTIER: f['notes'].append(SIMTIER[(f['corpus'], f['name'])]); f['sim'] = True
        if (f['corpus'], f['name']) in EXCT and st in ('NOT-ESTABLISHED', 'NO-EVIDENCE', 'UNCOVERED'): f['notes'].append(EXCT[(f['corpus'], f['name'])]); st = 'COVERED-CONTROL-TRIAL-EXCLUDED'
        kk = (f['corpus'], f['name'])
        if kk in RMU and st in CLOSED: f['notes'].append(RMU[kk])
        if kk in STALE and (kk in NOPEL or kk in HINTC): f['notes'].append('image_stale/ret-type note applies to the run credit only, not to the static IDENT-NOP-ELIDED proof (word identity covers the return): ' + STALE[kk])
        elif kk in STALE and (st in CLOSED or st == 'DEVIATION-TESTED'): f['notes'].append(STALE[kk]); st = 'NOT-ESTABLISHED'
        if kk in FAS and st in CLOSED: f['notes'].append(FAS[kk][1]); f['fas'] = FAS[kk][0]
        if kk in FPT and st not in CLOSED + ('DEVIATION-TESTED',): f['notes'].append(FPT[kk]); st = 'FAULT-PATH-TESTED'
        if kk in CFU and st not in CLOSED + ('DEVIATION-TESTED',): f['notes'].append(CFU[kk]); st = 'CONSTANT-FOLDED-UNREACHABLE'
        if kk in RUC and st not in CLOSED + ('DEVIATION-TESTED',): f['notes'].append(RUC[kk]); st = 'RETURN-UNCOMPARED-NO-CONSUMER'
        if kk in RUC and st == 'RETURN-UNCOMPARED-NO-CONSUMER' and RUCCLS.get(kk, '').startswith('NUMONLY') and f.get('numonly_runs'):
            # coordinator Dec 28: cite the real evidence FIRST (notes are cut at 1400 chars): the numeric-only run(s) and the consumer audit, then the older refusal noise
            _lead = [n_ for n_ in f['notes'] if 'NUMERIC-ONLY run recorded' in n_ and any(('run %s:' % r_) in n_ for r_ in f['numonly_runs'])] + [RUC[kk]]
            f['notes'] = _lead + [n_ for n_ in f['notes'] if n_ not in _lead and 'NOT credited (retype and rerun)' not in n_] + ['(older typed-v refusals of other runs omitted from this note; see the generator stderr list)']
            for r_ in sorted(f['numonly_runs']): f['evid'].append('numeric-only run ' + r_)
            f['evid'].append(RUC[kk].rsplit('[evidence ', 1)[-1].rstrip(']'))
        if RUCCLS.get(kk, '').startswith('NUMONLY') and not f.get('numonly_runs') and not os.environ.get('PROOF_NUMONLY_GATE_OFF'): sys.exit('proof_ledger: return_uncompared_no_consumer.tsv %s %s is class NUMONLY but no typed-v numeric-only run is recorded in ruc_numeric_only.tsv' % kk)
        if kk in PUB and st in CLOSED + ('RETURN-UNCOMPARED-NO-CONSUMER',):
            f['notes'].append('%d block(s) proven unreachable (excluded from the hit==total denominator): %s [static proof + independent re-verification + dead in stock: %s; %s]' % (PUB[kk][0], PUB[kk][1], PUB[kk][2], PUB[kk][3])); f['pub'] = PUB[kk][0]
        if kk in RLEFT and st in CLOSED: f['notes'].append(RLEFT[kk]); st = 'RETURN-UNCOMPARED-NO-CONSUMER'
        if kk in FAD and st in CLOSED: f['notes'].append(FAD[kk]); st = 'FORCED-ARM-DATA-POKE'
        if kk in DDU and st in CLOSED + ('COVERED-SHORT-EXTENT',): f['notes'].append(DDU[kk]); f['ddu'] = True; st = 'DEVIATION-TESTED'
        if kk in TVDEM and st in CLOSED: f['notes'].append(TVDEM[kk]); st = 'NO-EVIDENCE'
        if OLDAUD and (kk[0], kk[1], '') in OLDAUD and st in CLOSED:
            f['notes'].append('credit image not recorded (%s credit, no native-run head md5); G older-image audit Dec 29 (older_image_audit_dec29, old_vs_head_audit.tsv md5 4f57ee43; image 3e00644a located at ~/rung3/gleng_b12a5097/gleng_link/GLEngine_rebuilt, md5 verified): %s' % (st, 'PROVEN-STATIC row compared against stock and head by proof_static (provstatic_vs_stock_head.tsv md5 9e100781; 30 identical, 8 tail-jump stubs with equal words and same callee at offset 0)' if st == 'PROVEN-STATIC' else 'PROVEN-SEMANTIC row re-proved EQUIVALENT on the current head (smt_rerun_dec29)'))
        if kk in HARR and st in CLOSED + ('RETURN-UNCOMPARED-NO-CONSUMER',):
            _hk, _ha_, _he = HARR[kk]
            if _hk == 'REALIGN-FAIL': f['notes'].append('head-address demotion (coordinator Dec 29; G head_addr_audit_dec29): %s; credit rested on runs/proofs against an older head image, no unique entry in the head of record 20782dd9, so the credit is not carried; native rerun queued after the real jobs' % _he); st = 'NO-EVIDENCE'
            else: f['notes'].append('head address (G audit Dec 29, verdict %s): %s%s - %s' % (HAV.get(kk, '?'), _hk, (' at 0x' + _ha_) if _ha_ else '', _he))
        if f['corpus'] == 'GLEngine' and CHG:
            if st in CLOSED and not f.get('curexempt') and ((f['name'] in CHG and not f.get('g11')) or (f.get('g11') and f['name'] in CHG2)):
                f['notes'].append('closure was on the old GLEngine head; function CHANGED on 11fe9981 and not re-established there: demoted'); st = 'NOT-ESTABLISHED'
            elif st in CLOSED and not f.get('g11'):
                f['notes'].append('proved on ea5fcb98; stream-identical on 11fe9981; rerun pending (not counted as evidence on the current head)'); f['nohead'] = True
        if st in CLOSED and f['corpus'] == 'libGLProgrammability':
            f['notes'].append(('closed on glprog image d230ada0 (%s)' % IMG2[kk]) if kk in IMG2 else 'proved on image b7f2a7aa; identical instruction stream on d230ada0 (G diff c4eed96b: only _PopEofSrc and _yylex_CPP differ)')
        if st in CLOSED and (f['corpus'], f['name']) in SPECCL: f['spec'] = SPECCL[(f['corpus'], f['name'])]; f['notes'].append(('closure holds only over a restricted argument domain (%s): valid format/type/target/width and in-arena pointers (FNFUZZ_ARGSET/STACKSET). Statically validated callers: every GL entry path validates format/type before reaching this function (Userspace/evidence_324/final_stage/imaging_classify/RESULT.md, entry-path checks in stock GLEngine). Invalid-enum behaviour: identical stack-residue read of the unwritten glgConvertType output slots in both images, unreachable from the API (not a rebuilt defect; gdb swap proof in RESULT.md)' % f['spec']) if f['spec'].startswith('gleng_') else ('closure holds only under graph spec %s (the spec supplies the typed input objects to both images)' % f['spec']))
        # generic head-identity rule (closed rows only)
        f['hstat'] = '-'
        if st in CLOSED:
            _cur = CURHEAD.get(f['corpus']); _eh = f.get('evh') or ({LEGACY[f['corpus']]} if f['corpus'] in LEGACY else set())
            if not _cur or not _eh: f['hstat'] = 'unknown'
            elif _cur in _eh: f['hstat'] = 'current'
            else:
                _ch = [SDIFF.get((f['corpus'], h, _cur, f['name'])) or SDIFF.get((f['corpus'], h, _cur, '*')) for h in sorted(_eh)]
                if '0' in _ch: f['hstat'] = 'identical'; f['notes'].append('proved on %s; stream-identical on the current head %s (head_stream_diff); rerun pending' % (','.join(x[:8] for x in sorted(_eh)), _cur[:8]))
                elif '1' in _ch: f['hstat'] = 'changed'; f['nohead'] = True; f['notes'].append('closed on head %s; function CHANGED on the current head %s: old-head evidence does not count for the current head (stays closed under any image); re-proof pending' % (','.join(x[:8] for x in sorted(_eh)), _cur[:8]))
                else: f['hstat'] = 'undiffed'
        if (f['corpus'], f['name']) in DIRN: f['notes'].append(DIRN[(f['corpus'], f['name'])])
        if (f['corpus'], f['name']) in NOTES: f['notes'].append(NOTES[(f['corpus'], f['name'])])
        if (f['corpus'], f['name']) in EXCL:
            q = EXCL[(f['corpus'], f['name'])]
            f['notes'] = [n for n in f['notes'] if not n.startswith('DIFF in a head')] + [q[3]]; f['evid'].extend(q[4].split(';')); st = q[2]
        if st in CLOSED and (f['corpus'], f['name']) in CTLPEND:
            f['notes'].append(CTLPEND[(f['corpus'], f['name'])]); st = 'COVERED-CONTROLS-PENDING'
        if st == 'PROVEN-STATIC' and (f['corpus'], f['name']) in RELABEL: f['notes'].append(RELABEL[(f['corpus'], f['name'])][1]); f['evid'].append(RELABEL[(f['corpus'], f['name'])][0]); st = 'PROVEN-SEMANTIC'
        _un = _unreached_note((f['corpus'], f['name']))
        if _un and st not in CLOSED: f['notes'].append(_un)      # a closed row was proved/run over the whole function: the old unreached claim is superseded
        f['state'] = st
        # md5-matched audit (coordinator Dec 19): a block counts only if its run is md5-matched to the corpus current head, or the function is stream-identical between the run's image and the current head
        f['lean'] = None
        if st in CLOSED and f.get('covruns') and CURHEAD.get(f['corpus']):
            _cr = f['covruns']; _n = max(x[2] for x in _cr); _cur = CURHEAD[f['corpus']]
            def _stat(x):
                if x[1] == _cur: return 'M'
                _pv2 = PREVHEAD.get(f['corpus'])
                if _pv2 and x[1] != _cur and f['name'] in _pv2[1]: return '1'   # changed since the previous head: nothing older than the current head counts for it (Dec 20)
                if _pv2 and x[1] == _pv2[0]: return '1' if f['name'] in _pv2[1] else '0'   # run on the previous head: stream-identical unless in head_prev changed set (Dec 20)
                if f['corpus'] == 'GLEngine' and CHG: return '1' if f['name'] in (CHG2 if x[1].startswith('3b8fd502') else CHG) else '0'
                return SDIFF.get((f['corpus'], x[1], _cur, f['name'])) or SDIFF.get((f['corpus'], x[1], _cur, '*')) or 'undiffed'
            _all = [x for x in _cr if x[2] == _n]
            _good = [x for x in _all if _stat(x) in ('M', '0')]
            _gu = frozenset.intersection(*[x[3] for x in _good]) if _good else None
            _mm = [x for x in _all if _stat(x) == 'M']; _mu = frozenset.intersection(*[x[3] for x in _mm]) if _mm else None
            _lean = _mu is None or bool(_mu)   # matched runs alone leave a gap: some block rests on a non-matched run
            _bad = _gu is None or bool(_gu)               # blocks left uncovered by matched + stream-identical runs
            if _bad or _lean:
                _hs = sorted({x[1][:8] + ':' + _stat(x) for x in _all if _stat(x) != 'M'})
                f['lean'] = ('INSUFFICIENT' if _bad else 'tier2-stream-identical', ','.join(_hs), ','.join(sorted({_stat(x) for x in _all})))
                f['lean_demote'] = _bad
                if st == 'VERIFIED-DIFFERENTIAL' and _bad and any(_stat(x) != 'M' for x in _all):
                    f['notes'].append('md5 audit: blocks left uncovered by md5-matched + stream-identical runs while non-matched runs exist (%s): demoted' % f['lean'][1]); st = 'NOT-ESTABLISHED'; f['state'] = st
                elif st == 'VERIFIED-DIFFERENTIAL' and not _bad:
                    f['notes'].append('md5 audit: some block credit rests on run(s) on older head image(s) %s whose function is stream-identical to the current head (head_stream_diff / CHG): tier-2 label' % f['lean'][1])
                _mm = [x for x in _all if _stat(x) == 'M']
                if _bad and _mm:   # matched runs alone also leave gaps? only then is it a no-credit demotion candidate
                    pass

    # callee-closure HARD GUARD (coordinator Dec 19): run_stubs.tsv = run_id, function, stubbed_callee (from each run's stubs.txt, runlist_cov3.sh). A closed VERIFIED-DIFFERENTIAL row whose credited run stubbed an in-image callee
    # that is not itself closed / DEVIATION-TESTED is demoted (iterated to a fixpoint); real-callee runs are unaffected.
    _rs = os.path.join(PI, 'run_stubs.tsv'); RSTUB = {}
    if os.path.exists(_rs):
        for _l in open(_rs):
            _q = _l.rstrip('\n').split('\t')
            if not _l.startswith('#') and len(_q) >= 3: RSTUB.setdefault(_q[1], set()).add((_q[0], _q[2]))
    _chg = True
    while RSTUB and _chg:
        _chg = False
        for f in fn.values():
            if f['state'] != 'VERIFIED-DIFFERENTIAL': continue
            for (_run, _cal) in sorted(RSTUB.get(f['name'], ())):
                if any(r == _run for r, _ in f['runs']):
                    _c = fn.get((f['corpus'], _cal))
                    if _c is None or _c['state'] not in CLOSED + ('DEVIATION-TESTED', 'FAULT-PATH-TESTED', 'CONSTANT-FOLDED-UNREACHABLE', 'FORCED-ARM-DATA-POKE', 'RETURN-UNCOMPARED-NO-CONSUMER'):
                        f['notes'].append('callee-closure guard: credited run %s stubbed %s which is %s: demoted' % (_run, _cal, _c['state'] if _c else 'unknown')); f['state'] = 'NOT-ESTABLISHED'; _chg = True; break
    if True:
        with open(os.environ.get('LEDGER_AUDIT') or os.path.join(PI, 'audit_cross_run_md5.tsv'), 'w') as _o:
            _o.write('#corpus\tfunction\tstate\tkind\tnon_matched_run_heads:stream_status\tstatuses\n')
            for f in sorted([x for x in fn.values() if x.get('lean')], key=lambda x: (x['corpus'], x['name'])): _o.write('\t'.join([f['corpus'], f['name'], f['state']] + list(f['lean'])) + '\n')
            for f in sorted([x for x in fn.values() if x['state'] == 'VERIFIED-DIFFERENTIAL' and not x.get('covruns')], key=lambda x: (x['corpus'], x['name'])): _o.write('\t'.join([f['corpus'], f['name'], f['state'], 'NO-PER-RUN-COVERAGE', ','.join(sorted(r for r, _ in f['runs'])), '']) + '\n')   # closed on a differential run whose block coverage is not a per-run covout row: no per-run attribution
    # SMT DIFFERENT counterexamples later contradicted/explained by real runs (calibration of how far to trust a DIFFERENT): smt_comp/diff_explained.tsv corpus function reason evidence
    _dx = os.path.join(PI, 'smt_comp', 'diff_explained.tsv')
    if os.path.exists(_dx):
        for q in read_tsv(_dx):
            if len(q) >= 4 and not q[0].startswith('#'):
                f = fn.get((q[0], q[1]))
                if f is not None: f['notes'].append('SMT DIFFERENT counterexample explained (not a defect): %s; real-run evidence: %s' % (q[2], q[3]))
    # head pairing by mangled C++ name (G nohead_classified.tsv EXACT, Dec 18): a row whose static tier had no head address is an unfinished mapping, not 'no head'
    _hp = os.path.join(PI, 'head_pairing.tsv')
    if os.path.exists(_hp):
        for q in read_tsv(_hp):
            if q[0].startswith('#') or len(q) < 4 or not q[3]: continue
            f = fn.get((q[0], q[1]))
            if f is not None and f['head'] in ('-', '0x0', ''): f['head'] = q[3]; f['notes'].append(('head address from %s' % q[4][:200]) if q[4].startswith('Dec 29 head-address audit') else ('head paired by mangled name %s (G nohead_classified.tsv EXACT); static tier compared without demangling' % q[2]))
    # ---- compositional semantic tier (Tools/userspace/proof_smt_comp.py, Userspace/proof_inputs/smt_comp/results_*.tsv): a strict EQUIVALENT row is PROVEN-SEMANTIC
    # only when every internal callee is in a closed state (fixpoint, bottom-up) or is an import bound to the same symbol on both sides; the callee condition is recorded
    comp = {}
    IMGID = {'libGLProgrammability': 'proved on head glprog images md5 730e72556a72 (us_f7ee837fall/sbs) AND md5 d485e1f5bd84 (us_d230ada0/glprog = d230ada0 head), both EQUIVALENT with full mutant battery (smt_comp/d230ada0_31rows_result.tsv)'}
    cd = os.path.join(PI, 'smt_comp')
    if os.path.isdir(cd):
        for fnm in sorted(os.listdir(cd)):
            if fnm.startswith('results_') and fnm.endswith('.tsv'):
                for q in read_tsv(os.path.join(cd, fnm)):
                    if len(q) >= 8 and not q[0].startswith('#') and q[2] == 'EQUIVALENT' and q[6].startswith('witness:') and q[7] not in ('-', '') and 'SURVIVORS' not in q[7] and 'no applicable' not in q[7]:
                        comp[(q[0], q[1])] = (q[5], q[6], q[7])   # witness + full battery survived required
    # accepted real-run DIFFs (classified as faulting-access-order effects only; EQUIVALENT = equal on all inputs where neither side faults)
    acc = set()
    _ap = os.path.join(cd, 'diff_accepted.tsv')
    if os.path.exists(_ap):
        for q in read_tsv(_ap):
            if len(q) >= 2 and not q[0].startswith('#'): acc.add((q[0], q[1]))
    SMTKEEP = set()
    _kp = os.path.join(PI, 'smt_label_keep.tsv')
    if os.path.exists(_kp):
        for q in read_tsv(_kp):
            if len(q) >= 2 and not q[0].startswith('#'): SMTKEEP.add((q[0], q[1]))
    INTIMP = {}
    _ii = os.path.join(cd, 'internal_imports.tsv')
    if os.path.exists(_ii):
        for q in read_tsv(_ii):
            if len(q) >= 3 and not q[0].startswith('#'): INTIMP[(q[0], q[1])] = q[2]
    changed = True
    while changed and comp:
        changed = False
        for k, (cond, wit, bat) in comp.items():
            f = fn.get(k)
            if f is None or (f['state'] in CLOSED and not (f['state'] == 'VERIFIED-DIFFERENTIAL' and k in SMTKEEP)) or f['state'] == 'DEVIATION-TESTED': continue
            if k in CTLPEND:
                if f['state'] not in CLOSED + ('DEVIATION-TESTED', 'COVERED-CONTROLS-PENDING'): f['notes'].append(CTLPEND[k]); f['state'] = 'COVERED-CONTROLS-PENDING'
                continue   # coordinator Dec 28: a row listed in controls_pending.tsv is held out of the SMT compositional tier too (its static proof cites an earlier head; carry rule)   # coordinator Dec 18: a row proved by SMT keeps PROVEN-SEMANTIC; a differential close is recorded as supplementary evidence
            _was_vd = f['state'] == 'VERIFIED-DIFFERENTIAL'
            _rn = ' '.join(f['notes'])
            _m = re.search(r'runs: (\S+)', _rn)
            if not _m or ('AGREE' not in _m.group(1) and k not in acc): continue                  # needs >= 1 agreeing real run
            if '=DIFF' in _m.group(1) and k not in acc: continue                # a conflicting real run blocks ingest unless classified fault-order only
            internal = []
            for tok in [t.strip() for t in cond.split(';') if t.strip()]:
                if tok.startswith('indirect call'): continue
                if tok.startswith('import '):
                    _sym = tok[7:].split(':')[0].strip()
                    if (k[0], _sym) in INTIMP: internal.append(INTIMP[(k[0], _sym)])   # coordinator Dec 18: an 'import' stub defined inside the image is an internal callee, not an external symbol
                    continue
                internal.append(tok.split('=')[0])
            _open = [c for c in internal if not (fn.get((k[0], c)) is not None and (fn[(k[0], c)]['state'] in CLOSED or fn[(k[0], c)]['state'] == 'DEVIATION-TESTED'))]
            if _open and _m is not None and 'AGREE' in _m.group(1): f['notes'] = [n_ for n_ in f['notes'] if not n_.startswith('SMT EQUIVALENT conditional')] + ['SMT EQUIVALENT conditional on callee(s) not closed: %s (smt_comp proof treats them as identical; the callee bodies are not yet proven equal, so not counted closed)' % ', '.join(_open)]
            if not _open:
                f['state'] = 'PROVEN-SEMANTIC'; f['smt'] = 'EQUIVALENT-COMPOSITIONAL'
                if _was_vd: f['notes'].append('supplementary evidence: the differential runs also close this row (VERIFIED-DIFFERENTIAL basis, run evidence above); label follows the strongest independent basis (SMT)')
                f['evid'].append('Userspace/proof_inputs/smt_comp/results_%s.tsv' % k[0])
                f['notes'] = [n_ for n_ in f['notes'] if not n_.startswith('UNREACHED-NOT-RUN')]   # the SMT proof covers every path, run or not
                f['notes'].append('compositional SMT strict EQUIVALENT (proof_smt_comp.py: calls uninterpreted, args/memory equal at every call, same call order; EQUIVALENT = equal on all inputs where neither side faults, fault order and which wild access faults first NOT compared; %s; mutant battery %s); closed GIVEN callees (per-row callee condition): %s; image identity: %s%s' % (wit, bat, cond or 'none (leaf)', IMGID.get(k[0], 'head image per smt_comp results file'), '; real-run DIFF accepted as faulting-access-order only (diff_accepted.tsv)' if k in acc else ''))
                changed = True

    # ---- self-check (Dec 17): previous vs new row count per state; a row may not end in a LOWER-ranked state than in the previous ledger unless Userspace/proof_inputs/state_moves.tsv lists it (corpus, function, old, new, reason)
    RANK = {'NO-EVIDENCE': 0, 'NOT-ESTABLISHED': 1, 'UNCOVERED': 1, 'TRACE-EQUIVALENT': 2, 'COVERED-CONTROLS-PENDING': 3, 'COVERED-LOW-TRIALS': 3, 'COVERED-SHORT-EXTENT': 3, 'COVERED-CONTROL-TRIAL-EXCLUDED': 3, 'DEVIATION-TESTED': 4, 'DEVIATION-PARTIAL': 3, 'PROVEN-STATIC-UNREFERENCED': 3, 'ISOLATION-TESTED-HOLE': 3, 'ARGUMENT-DOMAIN-RESTRICTED': 3, 'D38-PENDING': 3, 'DEREF-HOLD': 3, 'CARRIED-WITH-OWNER': 3, 'FAULT-PATH-TESTED': 4, 'CONSTANT-FOLDED-UNREACHABLE': 4, 'FORCED-ARM-DATA-POKE': 4, 'RETURN-UNCOMPARED-NO-CONSUMER': 4}
    rk = lambda s_: 5 if s_ in CLOSED else RANK.get(s_, 0)
    oldst = {}; oldp = os.path.join(R, a.out)
    if os.path.exists(oldp):
        for l in open(oldp):
            q = l.rstrip('\n').split('\t')
            if len(q) > 5 and not l.startswith('#'): oldst[(q[0], q[1])] = q[5]
    moves = {}; mp = os.path.join(R, 'Userspace', 'proof_inputs', 'state_moves.tsv')
    if os.path.exists(mp):
        for l in open(mp):
            q = l.rstrip('\n').split('\t')
            if len(q) >= 5 and not l.startswith('#'): moves[(q[0], q[1], q[2], q[3])] = q[4]
    oc = collections.Counter(oldst.values()); nc = collections.Counter(f['state'] for f in fn.values())
    print('state counts previous -> new:')
    for s_ in STATES: print('  %-34s %5d -> %5d  (%+d)' % (s_, oc.get(s_, 0), nc.get(s_, 0), nc.get(s_, 0) - oc.get(s_, 0)))
    bad = [(k, oldst[k], f['state']) for k, f in ((k, fn[k]) for k in fn if k in oldst) if rk(f['state']) < rk(oldst[k]) and (k[0], k[1], oldst[k], f['state']) not in moves]
    if bad:
        for k, o_, n_ in bad[:int(os.environ.get('RET_SHOW', '40'))]: print('  DEMOTION without state_moves.tsv entry: %s %s %s -> %s' % (k[0], k[1], o_, n_))
        sys.exit('proof_ledger: %d row(s) moved to a lower state without an entry in state_moves.tsv; list them with a reason or restore the evidence' % len(bad))
    print('  current head, per-trial block credit verified: %d ; current head, raw coverage only (GLEngine g11_* runs): %d' % (sum(1 for f in fn.values() if f['state'] in CLOSED and not f.get('nohead')) - sum(1 for f in fn.values() if f['state'] in CLOSED and f['corpus'] == 'GLEngine' and f['state'] not in ('PROVEN-STATIC', 'PROVEN-SEMANTIC') and f.get('hstat') == 'current' and (f['corpus'], f['name']) not in PTC), sum(1 for f in fn.values() if f['state'] in CLOSED and f['corpus'] == 'GLEngine' and f['state'] not in ('PROVEN-STATIC', 'PROVEN-SEMANTIC') and f.get('hstat') == 'current' and (f['corpus'], f['name']) not in PTC)))
    print('  closed with evidence on the CURRENT head (GLEngine rows proved only on the old head excluded): %d of %d closed (%d GLEngine rows pending rerun on 11fe9981)' % (sum(1 for f in fn.values() if f['state'] in CLOSED and not f.get('nohead')), sum(1 for f in fn.values() if f['state'] in CLOSED), sum(1 for f in fn.values() if f['state'] in CLOSED and f.get('nohead'))))
    print('  FAULT-PATH-TESTED (same-address fault, inclusive line only, not strict): %d ; strict + DEVIATION-TESTED + FAULT-PATH-TESTED + CONSTANT-FOLDED-UNREACHABLE + FORCED-ARM-DATA-POKE = %d' % (nc.get('FAULT-PATH-TESTED', 0), sum(1 for f in fn.values() if f['state'] in CLOSED) + nc.get('DEVIATION-TESTED', 0) + nc.get('FAULT-PATH-TESTED', 0) + nc.get('CONSTANT-FOLDED-UNREACHABLE', 0) + nc.get('FORCED-ARM-DATA-POKE', 0) + nc.get('RETURN-UNCOMPARED-NO-CONSUMER', 0)))
    print('  RETURN-UNCOMPARED-NO-CONSUMER (stock tail exit, credit typed v/-, no reader of r3 per G audit; inclusive line only, NOT strict, NOT DEVIATION-TESTED): %d' % nc.get('RETURN-UNCOMPARED-NO-CONSUMER', 0))
    print('  CONSTANT-FOLDED-UNREACHABLE (arms non-executable by construction: read-only __text constant; inclusive line only, not strict): %d' % nc.get('CONSTANT-FOLDED-UNREACHABLE', 0))
    print('  FORCED-ARM-DATA-POKE (forced-arm closure; poked data, same poke both images, sc control 0; inclusive line only, not strict): %d' % nc.get('FORCED-ARM-DATA-POKE', 0))
    print('  DEVIATION-PARTIAL (deviation test observes only the rebuilt side; stock-side half pending; own line, NOT in strict, NOT in DEVIATION-TESTED, NOT in the headline): %d' % nc.get('DEVIATION-PARTIAL', 0))
    print('  PROVEN-STATIC-UNREFERENCED (identical by static compare, unreferenced code; own line, NOT strict, NOT in the headline): %d' % nc.get('PROVEN-STATIC-UNREFERENCED', 0))
    print('  CARRIED-WITH-OWNER (reachable chunk of an owner row; static support recorded, owner credit is per-trial hits; own line, NOT strict, NOT in the headline): %d' % nc.get('CARRIED-WITH-OWNER', 0))
    print('  DEREF-HOLD (stock dereferences an arg typed non-pointer in the credited run ledger; held outside strict and inclusive pending fact check): %d' % nc.get('DEREF-HOLD', 0))
    print('  D38-PENDING (real DT with rebuilt r3 = stock r3 + 0x7574 in some run; held outside strict and inclusive until G eligibility tool): %d' % nc.get('D38-PENDING', 0))
    print('  of which DEVIATION-TESTED rows classed D42 (stock-origin stack-fill dependence, rebuilt reproduces; inclusive only, never strict): %d' % len(D42E))
    print('  ARGUMENT-DOMAIN-RESTRICTED (stock out-of-bounds read outside the domain every direct stock call site uses; own line, NOT strict, NOT in the headline): %d' % nc.get('ARGUMENT-DOMAIN-RESTRICTED', 0))
    print('  ISOLATION-TESTED-HOLE (unowned text hole executed stock vs head3xx7 in isolation; own line, NOT strict, NOT in the headline): %d' % nc.get('ISOLATION-TESTED-HOLE', 0))
    _ru = set()
    _rf = os.path.join(PI, 'return_unverified_list.tsv')
    if os.path.exists(_rf):
        for l in open(_rf):
            q = l.rstrip('\n').split('\t')
            if not l.startswith('#') and len(q) >= 2: _ru.add((q[0], q[1]))
    RU_N = sum(1 for f in fn.values() if f['state'] in CLOSED and (f['corpus'], f['name']) in _ru)
    _pubrows = sorted(f['name'] for f in fn.values() if f['state'] in CLOSED and f.get('pub'))
    # typed-v head-scan gate (ON): strict rows credited only by v/- run ledgers (credit runs AGREE/AGREE-CTL) whose exact2 need is '-' are strict-clean only with verdict VOID-BOTH
    _hu = []; _hu_why = collections.Counter()
    for _f in fn.values():
        if _f['state'] not in CLOSED: continue
        _rr = RUNRET.get((_f['corpus'], _f['name']), {})
        _ty = {_rr.get(r_[0], '?') for r_ in _f.get('runs', []) if r_[1] in ('AGREE', 'AGREE-CTL')}
        if not (_ty and _ty <= {'v', '-'}): continue
        _t = TVT.get((_f['corpus'], _f['name']))
        _need = RETNEED.get((_f['corpus'], _f['name']))
        if _need != '-': continue   # stock defines r3/f1: disclosed through return_unverified_list.tsv, the typed-v rule does not apply
        if (_f['corpus'], _f['name']) in HACOPY: _f['notes'].append(HACOPY[(_f['corpus'], _f['name'])]); continue
        if _t is None: _hu.append(_f['name']); _hu_why['not in G table'] += 1
        elif _t[1] == 'NORETURN': _f['notes'].append('typed-v head-scan closure (G, md5 c9d3b122): NORETURN - no return path in either image (%s); r3/f1 at return is not observable, stays strict' % _t[2][:90])
        elif _t[1] != 'VOID-BOTH': _hu.append(_f['name']); _hu_why[_t[1]] += 1
    _har_bad = sorted(k for k, f_ in fn.items() if f_['state'] in CLOSED + ('RETURN-UNCOMPARED-NO-CONSUMER',) and HAV.get(k, 'OK-').startswith(('NOT-ENTRY', 'MISMATCH', 'PAIR-TIER', 'UNPAIRED', 'NO-HEAD')) and k not in HARR)
    if _har_bad:
        for k in _har_bad[:40]: print('  HEAD-ADDRESS CHECK: strict/RUC row %s %s (G verdict %s) has no head_addr_resolution.tsv entry' % (k[0], k[1], HAV.get(k)))
        sys.exit('proof_ledger: %d strict/RUC row(s) credited with a head address that is not a verified entry of the head of record and no resolution entry (refused)' % len(_har_bad))
    # run head-image md5 vs head of record (coordinator Dec 29): a strict row none of whose credit runs is on the head of record rests on stream identity; accepted only when the head address is a verified entry (G verdict OK-*) or has a resolution row of an accepted kind
    _OLDONLY = [k for k, f_ in fn.items() if f_['state'] in CLOSED and f_.get('evh') and CURHEAD.get(f_['corpus']) and not any(h_ == CURHEAD[f_['corpus']] for h_ in f_['evh'])]
    _OLDBAD = [k for k in _OLDONLY if not (HAV.get(k, '').startswith('OK-') or HARR.get(k, ('',))[0] in ('REALIGN-PASS', 'NATIVE-RUN-ENTRY-OK', 'STATIC-WORDS-AT-LEDGER-ADDR', 'NO-ADDR-DISCLOSED'))]
    if _OLDBAD:
        for k in sorted(_OLDBAD)[:40]: print('  RUN-HEAD CHECK: strict row %s %s credited only by runs on a non-current head image, head address not verified (G verdict %s)' % (k[0], k[1], HAV.get(k)))
        sys.exit('proof_ledger: %d strict row(s) credited only by runs on an older head image without a verified true head address (refused)' % len(_OLDBAD))
    print('  strict rows credited only by runs on an older head image (stream identity, head address verified or resolved): %d (%s)' % (len(_OLDONLY), ', '.join('%s %d' % kv for kv in sorted(collections.Counter(k[0] for k in _OLDONLY).items()))))
    if OLDAUD:
        _oc = collections.Counter(); _ot = collections.Counter(); _om = collections.Counter()
        for (_c_, _n_, _im), (_cl_, _mr_) in OLDAUD.items():
            if not _im: continue
            _ot[_im] += 1
            if _mr_.startswith(('STRICT', 'MASKED-IDENT')): _oc[_im] += 1
            if _mr_ == 'MASKED-IDENT': _om[_im] += 1
        _cm = collections.Counter(); _cp = collections.Counter()
        for _im, _ld, _mm in OLDCON: _cm[_im] += _mm; _cp[_im] += 1
        _una = sum(1 for k_ in OLDAUD if k_[2] == '')
        print('  credits on older images verified identical to head (G older_image_audit_dec29, commit d11d103e0, tables md5 4f57ee43 / e2976d28): ' + '; '.join('%s %d%s%s' % (_im, _oc[_im], ('/%d' % _ot[_im]) if _oc[_im] != _ot[_im] else '', (' (%d data-layout/const-pool masked, const_check %d mismatches over %d pairs)' % (_om[_im], _cm[_im], _cp[_im])) if _om[_im] else (' (const_check %d mismatches over %d pairs)' % (_cm[_im], _cp[_im]))) for _im in ('3b8fd502', 'ea5fcb98', '3e00644a', '76ef8913')) + '; 3e00644a image located (G5 gleng_b12a5097, md5 verified); %d PROVEN-STATIC/PROVEN-SEMANTIC rows without a recorded credit image carry a note; ea5fcb98 masked-diff rows (data-layout) %d resolved by const_check' % (_una, sum(1 for v_ in OLDAUD.values() if v_[1] == 'MASKED-DIFF')))
        print('  strict rows whose only credit image is not available for verification: %d (GLEngine 3b8fd502/ea5fcb98/3e00644a and VA 76ef8913 audited: 3e00644a located Dec 29 at G5 ~/rung3/gleng_b12a5097, md5 verified; location of credit images of GLDriver, GA, libGL and glprog was NOT audited here: not re-checked)' % 0)
    _doo = os.path.join(PI, 'dtor_order_only.tsv')
    if os.path.exists(_doo):
        _DOO = [tuple(_l.rstrip('\n').split('\t')[:2]) for _l in open(_doo) if not _l.startswith('#') and _l.strip()]
        _bad_doo = [k for k in _DOO if k in fn and fn[k]['state'] in CLOSED]
        if _bad_doo: sys.exit('proof_ledger: dtor_order_only.tsv rows must not be strict (coordinator Dec 29): %s' % _bad_doo)
        print('  address by order only (NOT ordinary strict; coordinator Dec 29): %d GLDriver rows (%s): head Register/IndexedSet dtor bodies are byte-identical, entry fixed by order position only; native runs j510/j513 pass every gate but are not credited (evidence/j510_j513_dtor_dec29); states: %s' % (len(_DOO), ', '.join(k[1] for k in _DOO), ', '.join('%s %d' % kv for kv in sorted(collections.Counter(fn[k]['state'] for k in _DOO if k in fn).items()))))
    _hn = [f_ for f_ in fn.values() if f_['state'] in CLOSED and HARR.get((f_['corpus'], f_['name']), ('',))[0] == 'NO-ADDR-DISCLOSED']
    _dt0 = [f_ for f_ in fn.values() if f_['state'] == 'DEVIATION-TESTED' and f_['head'] in ('-', '0x0', '')]
    print('  head address not recorded (disclosed, no demotion; run-time symbol resolution or no head symbol): strict %d (%s); DEVIATION-TESTED rows with head_addr 0x0/-: %d (%s)' % (len(_hn), ', '.join('%s %d' % kv for kv in sorted(collections.Counter(f_['corpus'] for f_ in _hn).items())), len(_dt0), ', '.join('%s %d' % kv for kv in sorted(collections.Counter(f_['corpus'] for f_ in _dt0).items()))))
    print('  strict per corpus: %s' % ', '.join('%s %d' % kv for kv in sorted(collections.Counter(f_['corpus'] for f_ in fn.values() if f_['state'] in CLOSED).items())))
    print('  head-address resolutions applied to strict/RUC rows: %s' % ', '.join('%s %d' % kv for kv in sorted(collections.Counter(HARR[k][0] for k, f_ in fn.items() if k in HARR and f_['state'] in CLOSED + ('RETURN-UNCOMPARED-NO-CONSUMER',)).items())))
    _nstrict2 = sum(1 for _f in fn.values() if _f['state'] in CLOSED)
    _ruset = set(_k for _k in _ru)
    _unver = {(_f['corpus'], _f['name']) for _f in fn.values() if _f['state'] in CLOSED and ((_f['corpus'], _f['name']) in _ru or _f['name'] in set(_hu))}
    print('  typed-v head-unverified (strict, NOT strict-clean; need - but head scan verdict is not VOID-BOTH, coordinator Dec 29): %d (%s)' % (len(_hu), ', '.join('%s %d' % kv for kv in sorted(_hu_why.items()))))
    # coordinator Dec 29 disclosures: PROVEN-SEMANTIC rows proved on older images (current head by stream-identity only, SMT rerun pending; list from G) and PROVEN-STATIC rows conditional on callee equivalence
    _psp = os.path.join(PI, 'proven_semantic_rerun_pending.tsv'); _PSP = set()
    if os.path.exists(_psp):
        for _l in open(_psp):
            _q = _l.rstrip('\n').split('\t')
            if not _l.startswith('#') and len(_q) >= 2: _PSP.add((_q[0], _q[1]))
    _psn = sum(1 for _f in fn.values() if _f['state'] == 'PROVEN-SEMANTIC' and (_f['corpus'], _f['name']) in _PSP)
    _psub = sum(1 for _f in fn.values() if _f['state'] == 'PROVEN-SEMANTIC' and any('stream-identical' in n_ or 'identical instruction stream' in n_ for n_ in _f['notes']))
    _STC = set()
    for _sf in glob.glob(os.path.join(PI, 'static', '*.tsv')):
        for _l in open(_sf):
            _q = _l.rstrip('\n').split('\t')
            if not _l.startswith('#') and len(_q) > 6 and _q[6] == 'calls': _STC.add((_q[0], _q[1]))
    _stn = sum(1 for _f in fn.values() if _f['state'] == 'PROVEN-STATIC' and (_f['corpus'], _f['name']) in _STC)
    _stt = sum(1 for _f in fn.values() if _f['state'] == 'PROVEN-STATIC')
    _SMR = set(); _smd = os.path.join(PI, 'evidence', 'smt_rerun_dec29'); _smr_ok = False
    if os.path.exists(os.path.join(_smd, 'res_all87_raw.tsv')):
        import hashlib as _h2
        if _h2.md5(open(os.path.join(_smd, 'res_all87_raw.tsv'), 'rb').read()).hexdigest() != 'a0887760c134fffdc4fd6d3cf62d5adc': sys.exit('proof_ledger: smt_rerun_dec29/res_all87_raw.tsv md5 differs from the pinned a0887760')
        for _fn_ in ('res_all87_raw.tsv', 'res_GLDriver_3ext.tsv'):
            for _l in open(os.path.join(_smd, _fn_)):
                _q = _l.rstrip('\n').split('\t')
                if not _l.startswith('#') and len(_q) >= 3 and _q[2] == 'EQUIVALENT': _SMR.add((_q[0], _q[1]))
        _smr_ok = True
        _r194 = os.path.join(_smd, 'res_rest194_all.tsv'); _R194 = {}
        if os.path.exists(_r194):
            for _fn_, _md in (('res_rest194_all.tsv', 'a2b2805ee2ad18a30e2a9e7d3a087c29'), ('rest_res_GLEngine.tsv', 'a2e76eb43cf5367578999731c2290bc5'), ('rest_res_libGLProgrammability.tsv', '90fe7fcd5494954e9143abbb900a8472'), ('rest_res_GLDriver.tsv', 'ede6ac50db5bf66f65354c212d446f70'), ('rest_res_GLDriver_1ext.tsv', '244d18781e4f58f35c22be80d5dffe0f'), ('README.md', '7f03ca52a18ea9959dc54dc3eb06db2e')):
                if _h2.md5(open(os.path.join(_smd, _fn_), 'rb').read()).hexdigest() != _md: sys.exit('proof_ledger: smt_rerun_dec29/%s md5 differs from the pinned %s' % (_fn_, _md[:8]))
            for _l in open(_r194):
                _q = _l.rstrip('\n').split('\t')
                if _q[0].startswith('#') or _q[0] == 'corpus' or len(_q) < 3 or _q[2] != 'EQUIVALENT': continue
                _SMR.add((_q[0], _q[1])); _R194[(_q[0], _q[1])] = 1
            _SMR.add(('libGL', 'dyld_stub_binding_helper'))
    if _smr_ok:
        _nps = sum(1 for _f in fn.values() if _f['state'] == 'PROVEN-SEMANTIC')
        _nre = sum(1 for _f in fn.values() if _f['state'] == 'PROVEN-SEMANTIC' and (_f['corpus'], _f['name']) in _SMR)
        _D1 = 'PROVEN-SEMANTIC re-proved on current heads: %d/%d (87 + 194: smt_rerun_dec29 commits 48f1f100b and a07b17e38, proof_smt_comp --k 3, no mutant battery; 87 + 193 SMT EQUIVALENT = %d, plus %d libGL static-IDENT row dyld_stub_binding_helper, not run; pins: res_all87_raw.tsv a0887760, res_rest194_all.tsv a2b2805e, per-corpus a2e76eb4/90fe7fcd/ede6ac50/244d1878, README 7f03ca52); rows not re-proved: %d; by the older note-based count, up to %d PROVEN-SEMANTIC rows rest on stream identity to the current head' % (_nre, _nps, _nre - 1, 1, _nps - _nre, _psub)
    else:
        _D1 = 'PROVEN-SEMANTIC rows proved on older images, current head by stream-identity only, SMT rerun pending: %s' % (('%d (list proven_semantic_rerun_pending.tsv from G)' % _psn) if _PSP else 'list from G ABSENT (rows whose note says stream-identical, an upper bound: %d)' % _psub)
    _cdir = os.path.join(PI, 'evidence', 'closure_dec29'); _D2 = None
    if os.path.exists(os.path.join(_cdir, 'closure_column.tsv')):
        import hashlib as _h4
        for _fn_, _md in (('closure_column.tsv', '94bb926be4141e097820ab8b4ef9e2ec'), ('closure_col.py', '497df3c6f22ef74e4b7d77274169e049'), ('README.md', 'fb44c9e9eb55cc671c7b7d1dc70128f7')):
            if _h4.md5(open(os.path.join(_cdir, _fn_), 'rb').read()).hexdigest() != _md: sys.exit('proof_ledger: closure_dec29/%s md5 differs from the pinned %s' % (_fn_, _md[:8]))
        _cl = {}
        for _l in open(os.path.join(_cdir, 'closure_column.tsv')):
            _q = _l.rstrip('\n').split('\t')
            if _q[0] != 'corpus' and len(_q) >= 11: _cl[(_q[0], _q[1])] = (_q[4], _q[10])
        _psk = {k for k, f_ in fn.items() if f_['state'] == 'PROVEN-STATIC' and k not in NOPEL and k not in HINTC}   # IDENT-NOP-ELIDED rows are outside the pinned column (G closure_dec29 predates them)
        if set(_cl) != _psk: sys.exit('proof_ledger: closure_column.tsv rows differ from the PROVEN-STATIC rows (%d vs %d; refused)' % (len(_cl), len(_psk)))
        _cc = collections.Counter(v[0] for v in _cl.values()); _cpc = collections.Counter((k[0], v[0]) for k, v in _cl.items())
        _blk = collections.Counter(v[1].split(':')[0] for v in _cl.values() if v[0] == 'OPEN')
        _D2 = 'PROVEN-STATIC closure (G closure_dec29 ab55a9af2, column md5 94bb926b; word identity, conditionality is on callee behaviour; no demotion): %d OPEN / %d CLOSED / %d leaf of %d; per corpus: %s; OPEN blockers (weakest callee state): %s' % (_cc['OPEN'], _cc['CLOSED'], _cc['CLOSED-LEAF'], len(_cl), '; '.join('%s %d OPEN/%d CLOSED/%d leaf' % (c_, _cpc[(c_, 'OPEN')], _cpc[(c_, 'CLOSED')], _cpc[(c_, 'CLOSED-LEAF')]) for c_ in sorted({k[0] for k in _cl})), ', '.join('%s %d' % kv for kv in sorted(_blk.items(), key=lambda z: -z[1])))
    if _D2 is None: _D2 = 'PROVEN-STATIC conditional on callee equivalence (closure column pending): %d rows with calls of %d PROVEN-STATIC' % (_stn, _stt)
    print('  ' + _D1); print('  ' + _D2)
    _SWRV = 'strict with return verified = strict - |RETURN-UNVERIFIED union typed-v head-unverified| (labelled; headline strict unchanged): %d - %d = %d (RETURN-UNVERIFIED %d, typed-v head-unverified %d, overlap %d)' % (_nstrict2, len(_unver), _nstrict2 - len(_unver), RU_N, len(_hu), RU_N + len(_hu) - len(_unver))
    print('  ' + _SWRV)
    _dump = os.environ.get('PROOF_DUMP_STRICT_RET')
    if _dump:   # H Dec 29 (coordinator): every strict row with the ret type of each credit run ledger
        with open(_dump, 'w') as _o:
            _o.write('#corpus\tfunction\tstate\texact2_need\tcredit_run_ret_types(run:ret)\tclass\n')
            for _f in sorted(fn.values(), key=lambda z: (z['corpus'], z['name'])):
                if _f['state'] not in CLOSED: continue
                _rr = RUNRET.get((_f['corpus'], _f['name']), {})
                _cr = sorted({r_[0] for r_ in _f.get('runs', []) if r_[1] in ('AGREE', 'AGREE-CTL')})
                _ty = {r_: _rr.get(r_, '?') for r_ in _cr}
                _set = set(_ty.values())
                _cl = 'v-only' if _set and _set <= {'v', '-'} else ('mixed-v' if _set & {'v', '-'} else ('typed-id' if _set else 'no-run-ledger'))
                _o.write('%s\t%s\t%s\t%s\t%s\t%s\n' % (_f['corpus'], _f['name'], _f['state'], RETNEED.get((_f['corpus'], _f['name']), '?'), ','.join('%s:%s' % kv for kv in _ty.items())[:600], _cl))
    # H Dec 29 (coordinator ruling): typed-d credit compares f1 with a 1e-5 RELATIVE tolerance (fnfuzz same(): bitwise equal OR both NaN OR |x-y| <= 1e-5*max(1,|x|,|y|)), not bit equality. Disclosure count only, no demotion.
    _dany = {}; _donly = {}
    for _f in fn.values():
        if _f['state'] not in CLOSED: continue
        _rr = RUNRET.get((_f['corpus'], _f['name']), {})
        _ts = {_rr.get(r_[0], '?') for r_ in _f.get('runs', []) if r_[1] in ('AGREE', 'AGREE-CTL')}
        if 'd' in _ts:
            _dany[_f['corpus']] = _dany.get(_f['corpus'], 0) + 1
            if _ts <= {'d'}: _donly[_f['corpus']] = _donly.get(_f['corpus'], 0) + 1
    _DTOL = 'strict rows whose credit rests on typed-d runs (f1 compared with 1e-5 RELATIVE tolerance, not bit equality; disclosure only, no demotion; coordinator Dec 29; count derived by the generator from the per-run ledger ret types of each row credit runs (Tools/userspace/h7_tools/count_typed_d.py on PROOF_DUMP_STRICT_RET) and independently reproduced by G from runs.tsv + run ledgers + ledger run tags (53: GLEngine 52, GLDriver 1; G first parse gave 45 from a tag-regex bug); the 49 only-d figure was not recomputed by G): %d (%s); of which every typed credit run is d: %d (%s)' % (sum(_dany.values()), ', '.join('%s %d' % kv for kv in sorted(_dany.items())), sum(_donly.values()), ', '.join('%s %d' % kv for kv in sorted(_donly.items())))
    print('  ' + _DTOL)
    # H Dec 29 (coordinator): per-row disclosures for rows whose credit was earned on an older image and whose head rerun shows a problem under classification (disclosure only, no demotion)
    _hd = os.path.join(PI, 'head_rerun_disclosures.tsv')
    _HRD = [l.rstrip('\n').split('\t') for l in open(_hd) if l.strip() and not l.startswith('#')] if os.path.exists(_hd) else []
    _HRDT = 'head-rerun disclosures (credit earned on an older image; head rerun shows an unresolved issue; disclosure only, no demotion; head_rerun_disclosures.tsv): %d%s' % (len(_HRD), (' (' + '; '.join('%s %s: %s' % (r_[0], r_[1], r_[2]) for r_ in _HRD) + ')') if _HRD else '')
    # nm guard (coordinator Dec 29; G found a stale Dec 15 GLDriver.nm disagreeing with 3935 of 3960 head addresses): the pinned head symbol tables Userspace/proof_inputs/nm/<corpus>.nm must agree with every ledger head address whose name they list; a stale/mismatching nm file is refused (libGL: 3 known duplicate-name helper symbols _restf26/_savef26/_savef28 excluded)
    for _c in ('GLDriver', 'GLEngine', 'GA', 'VA', 'libGLProgrammability', 'libGL'):
        _nmf = os.path.join(PI, 'nm', _c + '.nm')
        if not os.path.exists(_nmf): continue
        _nd = {}
        for _l in open(_nmf):
            _q = _l.split()
            if len(_q) >= 3:
                try: _nd[_q[2]] = int(_q[0], 16)
                except ValueError: pass
        _bad = [f_['name'] for f_ in fn.values() if f_['corpus'] == _c and str(f_.get('head', '-')).startswith('0x') and f_['name'] in _nd and _nd[f_['name']] != int(f_['head'], 16) and not (_c == 'libGL' and f_['name'] in ('_restf26', '_savef26', '_savef28'))]
        if _bad: sys.exit('proof_ledger: nm/%s.nm disagrees with %d ledger head addresses (stale head symbol table; first: %s): refused' % (_c, len(_bad), ', '.join(_bad[:3])))
    print('  ' + _HRDT)
    _NOPT = 'PROVEN-STATIC sub-class IDENT-NOP-ELIDED (word-identical after removing nops and re-indexing internal branches; coordinator ruling Dec 29; ident_nop_elided.tsv; in strict, counted separately; not in the pinned closure column, closure pending per callee for rows with calls; all 9 rows of G list 6d79e82ad incl. IRInst__replaceExtraData after G fragment addendum bedec8719): %d (%s)' % (len(NOPEL), ', '.join('%s %d' % kv for kv in sorted(collections.Counter(k[0] for k in NOPEL).items())))
    print('  ' + _NOPT)
    _HCT = 'PROVEN-STATIC sub-class IDENT-HINT-COMM (word-identical except a branch hint bit or rA<->rB of a commutative integer op; coordinator ruling Dec 29; ident_hint_comm.tsv; in strict, counted separately; not in the pinned closure column; the two StateCacheInsert rows have closure OPEN, conditional on open key callees): %d (%s)' % (len(HINTC), ', '.join(sorted(k[1] for k in HINTC)))
    print('  ' + _HCT)
    _pubruc = sorted('%s, %d blocks' % (f['name'], f['pub']) for f in fn.values() if f['state'] == 'RETURN-UNCOMPARED-NO-CONSUMER' and f.get('pub'))
    print('  proven-unreachable (RUC rows; inclusive only, credit RELIES on the excluded blocks; coordinator Dec 29): %d%s' % (len(_pubruc), (' (' + '; '.join(_pubruc) + ')') if _pubruc else ''))
    print('  proven-unreachable (strict rows) -- strict rows with proven-unreachable block exclusions (coordinator Dec 28; static proof + independent re-verification + dead in stock): %d%s' % (len(_pubrows), (' (' + ', '.join(_pubrows) + ')') if _pubrows else ''))
    print('  of which strict rows RETURN-UNVERIFIED (credited only by v/-/NONE-typed runs, not in the v-exit audit; r3/f1 never compared; coordinator Dec 27 disclosure): %d' % RU_N)
    _rv = os.path.join(PI, 'return_review_rows.tsv'); RV_D = RV_U = 0
    if os.path.exists(_rv):
        for l in open(_rv):
            q = l.rstrip('\n').split('\t')
            if l.startswith('#') or len(q) < 3: continue
            _f = fn.get((q[0], q[1]))
            if _f is not None and _f['state'] in CLOSED:
                if q[2].startswith('definite'): RV_D += 1
                elif q[2].startswith('unresolved'): RV_U += 1
    print('  ledger layouts found by the ret-column self-test (all mapped): %s' % ', '.join('%s x %d' % kv for kv in sorted(LEDGER_LAYOUTS.items())))
    print('  strict rows with unmeasured-return runs under review: %d (definite) + %d (unresolved)  (return_review_rows.tsv; coordinator Dec 28)' % (RV_D, RV_U))
    print('  strict %d + DEVIATION-TESTED %d = %d' % (sum(1 for f in fn.values() if f['state'] in CLOSED), nc.get('DEVIATION-TESTED', 0), sum(1 for f in fn.values() if f['state'] in CLOSED) + nc.get('DEVIATION-TESTED', 0)))

    # ---- write ledger
    with open(os.path.join(R, a.out), 'w') as o:
        o.write('#corpus\tfunction\tstock_addr\tsize\tshape\tstate\tevidence_ref\tcontrol_ref\tnotes\tdiff_evidence\tstatic_class\thead_addr\tsmt_verdict\ttrace_image\thead_evidence\thead_status\n')
        for f in fn.values():
            ev = ';'.join(dict.fromkeys(f['evid']))[:600]
            o.write('\t'.join([f['corpus'], f['name'], f['addr'], f['size'], f['shape'], f['state'], ev, ';'.join(f['ctl']), ' | '.join(f['notes'])[:1400],
                               f['diffev'], f['static'], f['head'], f['smt'], f['trace'], ','.join(sorted(x[:8] for x in f.get('evh', ()))), f.get('hstat', '-')]) + '\n')

    # ---- scoreboard
    total = len(fn)
    cnt = collections.Counter((f['corpus'], f['state']) for f in fn.values())
    closed = sum(1 for f in fn.values() if f['state'] in CLOSED)
    sha = git(R, 'rev-parse', '--short', 'HEAD').strip()
    L = []
    L.append('# Proof scoreboard (generated by Tools/userspace/proof_ledger.py - do not edit)\n')
    L.append('Repo HEAD %s; evidence refs: %s\n' % (sha, ', '.join('%s@%s' % (r, git(R, 'rev-parse', '--short', r).strip()) for r in refs) or 'working tree only'))
    L.append('**Strict rows with unmeasured-return runs under review: %d (definite) + %d (unresolved callee). The strict headline includes them until classified (real return -> demotion + typed rerun; leftover/passthrough -> RUC).**\n' % (RV_D, RV_U))
    L.append('## Headline\n')
    nlow = sum(1 for f in fn.values() if f['state'] == 'COVERED-LOW-TRIALS')
    nshort = sum(1 for f in fn.values() if f['state'] == 'COVERED-SHORT-EXTENT')
    nexct = sum(1 for f in fn.values() if f['state'] == 'COVERED-CONTROL-TRIAL-EXCLUDED'); nsim = sum(1 for f in fn.values() if f.get('sim'))
    ndt = sum(1 for f in fn.values() if f['state'] == 'DEVIATION-TESTED')
    nspec = {}
    for f in fn.values():
        if f['state'] in CLOSED and f.get('spec'): nspec[f['spec']] = nspec.get(f['spec'], 0) + 1
    L.append('**Counted in the strict count but run mode unverified (plain rerun pending, coordinator Dec 19; demoted if the rerun differs): %d (%s).**\n' % (sum(1 for f in fn.values() if (f['corpus'], f['name']) in RMU and f['state'] in CLOSED), ', '.join(sorted(k[1] for k in RMU if fn.get(k) is not None and fn[k]['state'] in CLOSED))))
    L.append('**D38-PENDING (a run has real DT with rebuilt r3 = stock r3 + 0x7574, the D38 class; held outside strict and inclusive until G eligibility tool): %d rows.**\n' % sum(1 for f in fn.values() if f['state'] == 'D38-PENDING'))
    L.append('**ARGUMENT-DOMAIN-RESTRICTED (stock OOB read, argument domain restricted at all direct stock call sites; own line, not strict, not in the headline): %d rows.**\n' % sum(1 for f in fn.values() if f['state'] == 'ARGUMENT-DOMAIN-RESTRICTED'))
    L.append('**ISOLATION-TESTED-HOLE (unowned text hole executed in isolation stock vs head3xx7; own line, not strict, not in the headline): %d rows.**\n' % sum(1 for f in fn.values() if f['state'] == 'ISOLATION-TESTED-HOLE'))
    L.append('**PROVEN-STATIC-UNREFERENCED (identical by word-for-word compare against head3xx7, but unreferenced code: own line, not strict, not in the headline until run in isolation): %d rows.**\n' % sum(1 for f in fn.values() if f['state'] == 'PROVEN-STATIC-UNREFERENCED'))
    L.append('**CARRIED-WITH-OWNER (reachable chunk of an owner row, static support recorded; owner credit is its per-trial hits; own line, not strict, not in the headline): %d rows.**\n' % sum(1 for f in fn.values() if f['state'] == 'CARRIED-WITH-OWNER'))
    L.append('**DEVIATION-PARTIAL (deviation test observes only the rebuilt side; stock-side half pending; own line, not strict, not in DEVIATION-TESTED): %d rows.**\n' % sum(1 for f in fn.values() if f['state'] == 'DEVIATION-PARTIAL'))
    L.append('**FAULT-PATH-TESTED (both images fault identically; blocks after the fault unvisited; inclusive line only, never strict): %d rows.**\n' % sum(1 for f in fn.values() if f['state'] == 'FAULT-PATH-TESTED'))
    L.append('**CONSTANT-FOLDED-UNREACHABLE (arms non-executable by construction: the selector is a read-only __text constant; static proof, no run; inclusive line only, never strict): %d rows.**\n' % sum(1 for f in fn.values() if f['state'] == 'CONSTANT-FOLDED-UNREACHABLE'))
    L.append('**FORCED-ARM-DATA-POKE (closure needs data pokes applied identically to both images, same-copy control 0; the poked states are not shown reachable from real inputs; inclusive line only, never strict): %d rows.**\n' % sum(1 for f in fn.values() if f['state'] == 'FORCED-ARM-DATA-POKE'))
    L.append('**Of which DEVIATION-TESTED as documented-deviation, unobservable (EH pads absent from the rebuilt GLDriver, #356; counted in the inclusive line only): %d.**\n' % sum(1 for f in fn.values() if f.get('ddu') and f['state'] == 'DEVIATION-TESTED'))
    L.append('**Of which closed with a fault-order-only accepted DIFF (fault_order_only_accepted.tsv; included in VERIFIED-DIFFERENTIAL, listed separately per coordinator Dec 18): %d.**\n' % sum(1 for f in fn.values() if f['state'] in CLOSED and f.get('foa')))
    _nad = {k: v for k, v in nspec.items() if k.startswith('gleng_')}; nspec = {k: v for k, v in nspec.items() if not k.startswith('gleng_')}
    L.append('**Of which closed under a graph spec (included in the strict count; closure holds only under that spec): %d (%s).**\n' % (sum(nspec.values()), ', '.join('%s %d' % kv for kv in sorted(nspec.items())) or 'none'))
    L.append('**Of which closed with stock-only forced-arm blocks (no rebuilt counterpart; unreachable in stock; patched stock images, same-copy 0 differ, covout hits the arm): %d (blocks: %d).**\n' % (sum(1 for f in fn.values() if f['state'] in CLOSED and f.get('fas')), sum(f.get('fas', 0) for f in fn.values() if f['state'] in CLOSED)))
    L.append('**Of which closed under argument-domain restriction (statically validated callers; included in the strict count; closure holds only over the restricted domain): %d (%s).**\n' % (sum(_nad.values()), ', '.join('%s %d' % kv for kv in sorted(_nad.items())) or 'none'))
    L.append('**Shown separately, NOT in the strict count: %d function(s) at COVERED-CONTROL-TRIAL-EXCLUDED (control trial 117 exclusion pending a user decision); %d function(s) in the simulated tier (trace_diff, 14 fnfuzz alarm-stub/status14 rows, partial body coverage).**\n' % (nexct, nsim))
    L.append('**Closed under the rule (>= %d trials/row for VERIFIED-DIFFERENTIAL): %d of %d (%.1f%%). Including COVERED-LOW-TRIALS (%d rows, trials too few, rerun pending): %d (%.1f%%). Demoted for short ledger extent (COVERED-SHORT-EXTENT): %d rows.**\n\n**DEVIATION-TESTED (deviation test passes, rest of the function not established; not closed): %d rows. Including them: %d (%.1f%%).**\n' % (MINTRIALS, closed, total, 100.0 * closed / total, nlow, closed + nlow, 100.0 * (closed + nlow) / total, nshort, ndt, closed + ndt, 100.0 * (closed + ndt) / total))
    L.append('**Proven-unreachable (RUC rows; inclusive only, credit relies on the excluded blocks): %d%s.**\n' % (len(_pubruc), (' (' + '; '.join(_pubruc) + ')') if _pubruc else ''))
    L.append('**Strict rows with proven-unreachable block exclusions (static proof + independent re-verification + dead in stock; blocks excluded from hit==total): %d%s.**\n' % (len(_pubrows), (' (' + ', '.join(_pubrows) + ')') if _pubrows else ''))
    L.append('**Of the strict rows, RETURN-UNVERIFIED (credited only by v/-/NONE-typed runs; r3/f1 never compared; not in the v-exit audit): %d.**\n' % RU_N)
    L.append('**' + _D1 + '.**\n'); L.append('**' + _D2 + '.**\n')
    L.append('**Typed-v head-unverified (strict, not strict-clean; exact2 need - but G head-scan verdict not VOID-BOTH): %d (%s).**\n' % (len(_hu), ', '.join('%s %d' % kv for kv in sorted(_hu_why.items()))))
    L.append('**' + _SWRV[0].upper() + _SWRV[1:] + '.**\n')
    L.append('**' + _DTOL[0].upper() + _DTOL[1:] + '.**\n')
    L.append('**' + _HRDT[0].upper() + _HRDT[1:] + '.**\n')
    L.append('**' + _NOPT[0].upper() + _NOPT[1:] + '.**\n')
    L.append('**' + _HCT[0].upper() + _HCT[1:] + '.**\n')
    L.append('**%d of %d functions closed (%.1f%%)** = PROVEN-STATIC + PROVEN-SEMANTIC + VERIFIED-DIFFERENTIAL + DOCUMENTED-DEVIATION + INTEGRATION-COVERED.\n' % (closed, total, 100.0 * closed / total))
    _ga = _gb = 0
    _hp = os.path.join(PI, 'head_pairing.tsv')
    if os.path.exists(_hp):
        _gs = {_q[1] for _q in (_l.rstrip('\n').split('\t') for _l in open(_hp)) if len(_q) >= 5 and _q[0] == 'GLDriver' and 'gld59 pair_check tier A-MATCH' in _q[4]}
        _gbs = {_q[1] for _q in (_l.rstrip('\n').split('\t') for _l in open(_hp)) if len(_q) >= 5 and _q[0] == 'GLDriver' and 'gld59 pair_check tier B-STRUCT' in _q[4]}
        _ga = sum(1 for f in fn.values() if f['corpus'] == 'GLDriver' and f['name'] in _gs and f['state'] in CLOSED); _gb = sum(1 for f in fn.values() if f['corpus'] == 'GLDriver' and f['name'] in _gbs and f['state'] in CLOSED)
    L.append('**GLDriver rows closed through anonymous head pairings (gld59): %d A-MATCH + %d B-STRUCT; pairing basis = structure + behavioural differential (equal results over 100 trials, informative rotated control, full stock-block coverage); a later mispair demotes the row (pairing_mispairs.tsv).**\n' % (_ga, _gb))
    _nh = sum(1 for f in fn.values() if f['state'] in CLOSED and f.get('nohead'))
    _hs = collections.Counter(f.get('hstat') for f in fn.values() if f['state'] in CLOSED)
    _raw = sum(1 for f in fn.values() if f['state'] in CLOSED and f['corpus'] == 'GLEngine' and f['state'] not in ('PROVEN-STATIC', 'PROVEN-SEMANTIC') and f.get('hstat') == 'current' and (f['corpus'], f['name']) not in PTC)
    L.append('**Current head in two tiers (coordinator Dec 18): %d closed on the current head with per-trial block credit verified OR static/SMT proof (all glprog/GLDriver/GA/VA/libGL rows plus every GLEngine static/SMT row; reclassified Dec 19: 64 GLEngine static/SMT rows had been counted in the raw tier); %d GLEngine VERIFIED-DIFFERENTIAL rows closed on the current head on RAW union coverage only (g11_* runs log no per-trial stock status, so the block-credit rule is not yet checkable; same basis as their old-head closures; chain35 per-trial GLEngine stage will move or demote them). Sum = %d.**\n' % (closed - _nh - _raw, _raw, closed - _nh))
    L.append('**Two numbers: %d closed (any image identity); %d closed with evidence on the current head.** Not counted on the current head: %d rows (%d GLEngine rows proved on ea5fcb98 only and stream-identical on 11fe9981, rerun pending; %d changed functions whose old-head evidence does not carry over, re-proof pending). Rows proved on an older head whose stream is IDENTICAL on the current head count as current-head closures (note: stream-identical, rerun pending): %d rows.\n' % (closed, closed - _nh, _nh, _nh - _hs.get('changed', 0), _hs.get('changed', 0), _hs.get('identical', 0)))
    _hc = collections.Counter((f['corpus'], f.get('hstat', '-')) for f in fn.values() if f['state'] in CLOSED or f.get('hstat') == 'demoted')
    L.append('**Closed rows by head evidence (coordinator Dec 19; ledger column head_status): ' + '; '.join('%s: re-run on the current head %d, older-head evidence only (stream-identical, rerun pending) %d' % (k, _hc.get((k, 'current'), 0), _hc.get((k, 'identical'), 0)) for k in sorted(CURHEAD)) + '.**\n')
    if CURHEAD:
        L.append('**Head identity of closed rows (issue #353; current head per corpus from head_identity.tsv):** ' + '; '.join('%s: %s' % (k, ', '.join('%s %d' % (st_, n) for (c_, st_), n in sorted(_hc.items()) if c_ == k)) for k in sorted(CURHEAD)) + '. current = evidence on the current head; identical = proved on an older head, instruction stream identical, rerun pending; undiffed = no stream diff for that pair yet; demoted = function changed.\n')
    L.append('| corpus | functions | ' + ' | '.join(STATES) + ' | closed |')
    L.append('|---|---:|' + '---:|' * (len(STATES) + 1))
    for key, _ in CORPORA:
        n = sum(1 for f in fn.values() if f['corpus'] == key)
        c = sum(cnt[(key, s)] for s in CLOSED)
        L.append('| %s | %d | %s | %d |' % (key, n, ' | '.join(str(cnt[(key, s)]) for s in STATES), c))
    L.append('| **all** | %d | %s | %d |' % (total, ' | '.join(str(sum(cnt[(k, s)] for k, _ in CORPORA)) for s in STATES), closed))
    L.append('')
    tr = collections.Counter((f['corpus'], f['trace']) for f in fn.values() if f['trace'] != '-')
    ntr = sum(v for (k_, im), v in tr.items() if im == 'pre-head')
    L.append('**%d rows trace-equivalent on a STALE image (3c4e11b1, not the head), not a state and not in the table above; %d libGL rows are TRACE-EQUIVALENT on the head image.**\n' % (ntr, tr[('libGL', 'head')]))
    L.append('## TRACE-EQUIVALENT (not closed; coordinator decides)\n')
    L.append('Rows with an agreeing unicorn trace-differential (Tools/userspace/proof_trace.py). `head` = re-executed on the head image (libGL stub check, mismatch control 0/890); `pre-head` = F censuses on the 3c4e11b1 image, stale. Rows that are also closed or hold an open DIFF are listed in the overlay column only.\n')
    L.append('| corpus | rows with trace evidence (head) | (pre-head) | of which state TRACE-EQUIVALENT |')
    L.append('|---|---:|---:|---:|')
    for k, _ in CORPORA:
        L.append('| %s | %d | %d | %d |' % (k, tr[(k, 'head')], tr[(k, 'pre-head')], cnt[(k, 'TRACE-EQUIVALENT')]))
    L.append('')
    L.append('## Evidence classes behind the not-closed states\n')
    de = collections.Counter((f['corpus'], f['diffev']) for f in fn.values())
    if SIGREFUSED:
        sys.stderr.write('proof_ledger: signature/deref gates REFUSED %d run row(s) in %d run(s) (declared float/double parameter not typed f/d, or dereferenced position typed i/n/f/d, in the ledger pc; each row note names the gate):\n' % (sum(len(x[2]) for x in SIGREFUSED), len(SIGREFUSED)))
        for _rid, _co, _nms in SIGREFUSED: sys.stderr.write('  %s %s: %d rows (first: %s)\n' % (_rid, _co, len(_nms), ', '.join(_nms[:4])))
    if RETREFUSED:
        _nr = sum(len(x[2]) for x in RETREFUSED)
        sys.stderr.write('proof_ledger: ret-type check REFUSED %d run row(s) in %d run(s) (ledger typed v, stock audit says r3/f1 defined):\n' % (_nr, len(RETREFUSED)))
        for _rid, _co, _nms in RETREFUSED: sys.stderr.write('  %s %s: %s\n' % (_rid, _co, ', '.join(_nms)))
        L.append('**Ret-type ingest check: %d run row(s) in %d run(s) refused credit (ledger typed v where stock defines r3/f1); listed on stderr of the generator.**' % (_nr, len(RETREFUSED)))
    L.append('Head-image differential runs ingested (Userspace/proof_inputs/runs.tsv): ' +
             ', '.join('%s: %d AGREE-CTL / %d AGREE / %d DIFF' % (k, de[(k, 'AGREE-CTL-NOCOV')], de[(k, 'AGREE-NOCOV')], de[(k, 'DIFF')]) for k, _ in CORPORA if sum(de[(k, x)] for x in ('AGREE-CTL-NOCOV', 'AGREE-NOCOV', 'DIFF'))) or 'none')
    L.append('')
    sc = collections.Counter((f['corpus'], f['static']) for f in fn.values())
    L.append('Static tier (stock vs head code, proof_static.py): ' + '; '.join(
        '%s: %s' % (k, ' '.join('%s=%d' % (c2, sc[(k, c2)]) for c2 in ('IDENT', 'IDENT-DATAREF', 'DIFF', 'DIFF-LEN', 'NO-HEAD') if sc[(k, c2)])) for k, _ in CORPORA))
    L.append('')
    sm = collections.Counter((f['corpus'], f['smt']) for f in fn.values() if f['smt'] != '-')
    if sm:
        L.append('## Semantic tier pilot (Tools/userspace/proof_smt.py; bounded z3 equivalence of leaf, loop-free, call-free integer code; strict EQUIVALENT counted as PROVEN-SEMANTIC, every other verdict not counted)\n')
        vs = sorted({v for (_, v) in sm})
        L.append('| corpus | tried | ' + ' | '.join(vs) + ' |')
        L.append('|---|---:|' + '---:|' * len(vs))
        for k, _ in CORPORA:
            t = sum(sm[(k, v)] for v in vs)
            if t:
                L.append('| %s | %d | %s |' % (k, t, ' | '.join(str(sm[(k, v)]) for v in vs)))
        L.append('')
    ap_ = os.path.join(PI, 'audit', 'AUDIT.md')
    if os.path.exists(ap_):
        L.append(open(ap_).read())
    L.append('## Largest not-closed classes and what would close them\n')
    cls = collections.Counter()
    for f in fn.values():
        if f['state'] in CLOSED:
            continue
        cls[(f['state'], f['corpus'], f['shape'], f['static'])] += 1
    L.append('| count | state | corpus | shape | static tier | what closes it |')
    L.append('|---:|---|---|---|---|---|')
    def closes(st, shape, static):
        if st == 'UNCOVERED':
            return 'address-identical harness (stock and copy agree), then rerun with controls and coverage'
        if st == 'NOT-ESTABLISHED':
            return 'classify the open DIFF (root cause / deliberate-deviation test) or add per-function control + block coverage'
        if shape == 'leaf':
            return 'semantic (SMT) tier on stock vs rebuilt code; else a differential run with controls and coverage'
        if static == 'NO-HEAD':
            return 'name has no counterpart in the rebuilt image (renamed/inlined/split): map it first'
        return 'put it in a head-image differential ledger with controls and block coverage; deviation test if deliberate'
    for (st, c, shp, sta), n in cls.most_common(18):
        L.append('| %d | %s | %s | %s | %s | %s |' % (n, st, c, shp, sta, closes(st, shp, sta)))
    L.append('')
    L.append('Counts above are over the master lists (%d functions; %d duplicate-name rows ignored).' % (total, sum(f['dups'] for f in fn.values())))
    # final image set: pending fix branches and the ledger rows each touches (fork H, Dec 15)
    fsp = os.path.join(R, 'Userspace/proof_inputs/final_set/affected.tsv')
    if os.path.exists(fsp):
        stl = {(f['corpus'], f['name']): f['state'] for f in fn.values()}
        L.append('\n## Final image set (pending fix branches)\n')
        L.append('The ledger measures the HEAD set (GLEngine 39c99603, GLDriver bb5744bd, ...). Head is not final: the branches below change GLEngine code. '
                 'NOTE (coordinator Dec 20): head3xx6->head3xx7 identical means CARRY between two rebuilt heads only, NOT identity with the stock binary; libGL stock (ac62ab01) vs head (6b3df3d6): 0 identical, 896 changed, 1 absent (Userspace/proof_inputs/evidence/libgl_stock_vs_head6b3df3d6_dec20.tsv). '
                 'Rows whose function words are byte-identical between head and the final image (modulo the uniform layout shift, see `proof_imgdiff.py`) keep their evidence; '
                 'the rows listed here must be re-measured on the final set. `_glUniformMatrix4fvARB_Comp` is closed on image 6c78c0d6 only (see its note).\n')
        L.append('| branch | sha | function | state on head | how determined |\n|---|---|---|---|---|')
        for ln in open(fsp):
            if ln.startswith('#') or not ln.strip(): continue
            b, sh, fn, how = ln.rstrip('\n').split('\t')
            L.append('| %s | %s | `%s` | %s | %s |' % (b, sh, fn, stl.get(('GLEngine', fn), '?'), how))
        L.append('\nBehavioural callers (direct bl in the head image, `final_set/callers_of_changed.tsv`): closed rows whose callee changes are `_glDrawPixels_CompExec` and `_gleGetSeparableFilter` (VERIFIED-DIFFERENTIAL, both call changed functions of g324-gleng-convert-4args); they keep their own bytes but their runs exercised the head callee and are flagged for a rerun on the final set.\n')
    open(os.path.join(R, a.scoreboard), 'w').write('\n'.join(L) + '\n')
    sys.stderr.write('%d functions, %d closed (%.1f%%); tags from text: %d lines; deviations credited: %d\n' % (total, closed, 100.0 * closed / total, nunk, ndev))


if __name__ == '__main__':
    main()
