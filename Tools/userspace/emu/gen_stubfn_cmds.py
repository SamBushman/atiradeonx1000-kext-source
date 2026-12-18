#!/usr/bin/env python3
"""gen_stubfn_cmds.py SPEC_DIR STOCK_MACHO HEAD_MACHO LEDGER_DIR : g5_cmds_stubfn.tsv for the rows whose g5_cmds note says internal-callee (fork F, Dec 18).
Direct internal callees -> FNFUZZ_STUBFN (SADDR=RADDR[:N]:VALUE, head offsets = the HEAD image's own symbol addresses; per-call schedules in path order); indirect calls are forced by the spec's `fnq` slots
(no STUBFN needed); a spec with an INDIRECT-CALL-SLOT-NOT-FORCEABLE line is reported not forceable. Binary: fnfuzz_stubfn2 (call-count STUBFN)."""
import sys, os, re, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import solve_reach as sr
D, STOCK, HEAD, LD = sys.argv[1:5]
hsyms = sr.load_macho(HEAD)[2]; hc = collections.Counter(hsyms.values()); hn = {n: a for a, n in hsyms.items()}; stock = sr.Image(STOCK)
cmds = {tuple(l.split('\t')[:2]): l.rstrip('\n') for l in open(D + '/g5_cmds.tsv')}; out = []; st = collections.Counter()
for k, line in sorted(cmds.items()):
    p = line.split('\t'); note = p[5] if len(p) > 5 else ''
    pass
    spec = D + '/' + re.search(r'solver_run\.sh \S+ \S+ (\S+\.spec)', p[4]).group(1); txt = open(spec).read().split('\n'); why = None
    if any(x.startswith('# INDIRECT-CALL-SLOT-NOT-FORCEABLE') for x in txt): why = 'indirect call slot not resolvable in the model'
    seq = collections.OrderedDict(); items = []
    if not why:
        for x in txt:
            m = re.match(r'# INTERNAL-CALLEE (0x[0-9a-f]+) (\S+) returns (0x[0-9a-f]+)', x)
            if not m: continue
            a = int(m.group(1), 16)
            if a == 0: continue
            seq.setdefault(a, []).append(m.group(3))
        for a, vals in seq.items():
            n = stock.syms.get(a)
            if n is None: why = 'callee %x has no stock symbol' % a; break
            if hc.get(n, 0) != 1 and ('%s_%08x' % (n, a)) in hn: n = '%s_%08x' % (n, a)       # the head disambiguates same-named static functions with an _<stock addr> suffix
            if hc.get(n, 0) != 1: why = 'callee %s has no unique head symbol' % n; break
            off = hn[n]
            if len(set(vals)) == 1: items.append('%x=%x:%s' % (a, off, vals[0]))
            elif len(vals) > 64: why = 'too many scheduled calls'; break
            else: items += ['%x=%x:%d:%s' % (a, off, i + 1, v) for i, v in enumerate(vals)]
    if not why and not items and not any(' fnq ' in x for x in txt): continue      # nothing to force: the plain command stands
    if why: st[why[:45]] += 1; out.append(p[:5] + ['STUBFN-NOT-FORCEABLE: ' + why]); continue
    st['ok'] += 1
    argfnq = any(re.match(r'\s+arg \d+ fnq ', x) for x in txt)      # `arg N fnq` needs the stubfn_cov2 binary (FAULT + STUBFN + arg-form)
    pre = 'FNFUZZ_BIN=~/rung3/g181_g1/%s ' % ('fnfuzz_stubfn_cov2' if argfnq else 'fnfuzz_stubfn2')       # FAULT rows additionally need the graph-spec FAULT fix (see COVERAGE_SUMMARY) + (('FNFUZZ_STUBFN=%s ' % ','.join(items)) if items else '')
    out.append(p[:4] + [pre + p[4], 'stubfn2' if items else 'fnq-slots-only'])
open(D + '/g5_cmds_stubfn.tsv', 'w').write('\n'.join('\t'.join(x) for x in out) + '\n'); print(dict(st), len(out))
