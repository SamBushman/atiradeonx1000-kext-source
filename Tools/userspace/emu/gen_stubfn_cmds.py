#!/usr/bin/env python3
"""gen_stubfn_cmds.py SPEC_DIR STOCK_MACHO HEAD_MACHO LEDGER_DIR : g5_cmds_stubfn.tsv for the rows whose g5_cmds note says internal-callee (fork F, Dec 18).
Direct internal callees -> FNFUZZ_STUBFN (SADDR=RADDR[:N]:VALUE, head offsets = the HEAD image's own symbol addresses; per-call schedules in path order); indirect calls are forced by the spec's `fnq` slots
(no STUBFN needed); a spec with an INDIRECT-CALL-SLOT-NOT-FORCEABLE line is reported not forceable. Binary: fnfuzz_stubfn_cov4 (call-count STUBFN, arg-fnq, FAULT under a graph spec, coverage layer)."""
import sys, os, re, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import solve_reach as sr
D, STOCK, HEAD, LD = sys.argv[1:5]
hsyms = sr.load_macho(HEAD)[2]; hc = collections.Counter(hsyms.values()); hn = {n: a for a, n in hsyms.items()}; stock = sr.Image(STOCK)
impl = {}
for l_ in open(LD + '/imp_real.tsv'):
    q_ = l_.split('\t')
    if len(q_) > 3 and not l_.startswith('#'): impl[q_[2]] = q_[1]
cmds = {tuple(l.split('\t')[:2]): l.rstrip('\n') for l in open(D + '/g5_cmds.tsv')}; out = []; st = collections.Counter()
for k, line in sorted(cmds.items()):
    p = line.split('\t'); note = p[5] if len(p) > 5 else ''
    pass
    spec = D + '/' + re.search(r'solver_run\.sh \S+ \S+ (\S+\.spec)', p[4]).group(1); txt = open(spec).read().split('\n'); why = None
    if any(x.startswith('# INDIRECT-CALL-SLOT-NOT-FORCEABLE') for x in txt): why = 'indirect call slot not resolvable in the model'
    seq = collections.OrderedDict(); items = []; impouts = {}
    if not why:
        for x in txt:
            m = re.match(r'# INTERNAL-CALLEE (0x[0-9a-f]+) (\S+) returns (0x[0-9a-f]+|\*\w+)', x)
            if not m: continue
            a = int(m.group(1), 16)
            if a == 0: continue
            seq.setdefault(a, []).append(m.group(3))
        outs = collections.defaultdict(list)                       # (callee addr, call ordinal) -> ['rK+0xOFF=0xHEX']
        for x in txt:
            mo = re.match(r'# CALLOUT (0x[0-9a-f]+) (\d+) (r\d+\+0x[0-9a-f]+=0x[0-9a-f]+)', x)
            if mo: outs[(int(mo.group(1), 16), int(mo.group(2)))].append(mo.group(3))
        impouts = {}                                                # import callee out-params ride on FNFUZZ_FAULT items: name:N:VAL/rK+OFF=HEX
        for (oa, on), ol in outs.items():
            if oa not in seq:
                nm_ = sr.import_stubs(stock).get(oa)
                if nm_ is None: why = 'CALLOUT callee %x is neither a stubbed internal callee nor an import' % oa
                else: impouts[((nm_[1:] if nm_.startswith('_') else nm_), on)] = ol
        for a, vals in seq.items():
            if why: break
            n = stock.syms.get(a)
            if n is None: why = 'callee %x has no stock symbol' % a; break
            if hc.get(n, 0) != 1 and ('%s_%08x' % (n, a)) in hn: n = '%s_%08x' % (n, a)       # the head disambiguates same-named static functions with an _<stock addr> suffix
            if hc.get(n, 0) != 1 and hc.get('_raw_entry_%x' % a, 0) == 1: n = '_raw_entry_%x' % a        # the head names a stock function it keeps without a symbol `_raw_entry_<stock address>`
            if hc.get(n, 0) != 1: why = 'callee %s has no unique head symbol' % n; break
            off = hn[n]
            if any(oa == a for (oa, _n) in outs):
                items += ['%x=%x:%d:%s%s' % (a, off, i + 1, v, ''.join('/' + o for o in outs.get((a, i + 1), []))) for i, v in enumerate(vals)]
            elif len(set(vals)) == 1: items.append('%x=%x:%s' % (a, off, vals[0]))
            elif len(vals) > 64: why = 'too many scheduled calls'; break
            else: items += ['%x=%x:%d:%s' % (a, off, i + 1, v) for i, v in enumerate(vals)]
    if why: st[why[:45]] += 1; out.append(p[:5] + ['STUBFN-NOT-FORCEABLE: ' + why]); continue
    st['ok'] += 1
    argfnq = any(re.match(r'\s+arg \d+ fnq ', x) for x in txt)      # `arg N fnq` needs the stubfn_cov2 binary (FAULT + STUBFN + arg-form)
    pre = 'FNFUZZ_BIN=~/rung3/g181_g1/%s ' % 'fnfuzz_stubfn_cov8' + (('FNFUZZ_STUBFN=%s ' % ','.join(items)) if items else '')      # FAULT rows additionally need the graph-spec FAULT fix (see COVERAGE_SUMMARY)
    cmd = p[4]; typ = p[2]; poke = ''
    sm = re.search(r'# STACK-DEPENDENT.*?entry\): (.*?) - a real run', '\n'.join(txt))
    spk = ['+0x%s:%s-sp' % (m_.group(1), m_.group(2)) for m_ in (re.match(r'# STACKPOKE-SP \+0x([0-9a-f]+) (arg\d+[+-]0x[0-9a-f]+)', x) for x in txt) if m_]
    if spk and not sm: poke = 'FNFUZZ_STACKPOKE=%s ' % ','.join(spk)
    if sm:                                                      # caller-frame bytes (+offsets above the entry SP): FNFUZZ_STACKPOKE (G, cov5); bytes below SP are callee-written locals (CALLOUT) or unexplained
        pb = [(int(x.split('=')[0], 16), x.split('=')[1]) for x in sm.group(1).split()]
        if any(o < 0 for o, _ in pb): st['stack bytes below SP unattributed'] += 1; out.append(p[:5] + ['STACK-BELOW-SP-NOT-FORCEABLE: needs attribution to a callee out-parameter']); continue
        if len(pb) > 256 or any(o < 24 or o > 0x400 for o, _ in pb): st['stack poke out of range'] += 1; out.append(p[:5] + ['STACKPOKE-NOT-FORCEABLE: %d bytes (limit 256, offsets 24..0x400)' % len(pb)]); continue
        poke = 'FNFUZZ_STACKPOKE=%s ' % ','.join(['+0x%x:%s' % (o, b) for o, b in pb] + spk)
    if impouts:
        fm = re.search(r"FNFUZZ_FAULT='([^']*)'", cmd); fl = fm.group(1).split(',') if fm else []
        for (nm_, on), ol in impouts.items():
            hit_ = [i for i, it in enumerate(fl) if it.startswith('%s:%d:' % (nm_, on))]
            if hit_: fl[hit_[0]] += ''.join('/' + o for o in ol)
            else: fl.append('%s:%d:0x0%s' % (nm_, on, ''.join('/' + o for o in ol)))
        newf = "FNFUZZ_FAULT='%s'" % ','.join(fl)
        cmd = cmd.replace(fm.group(0), newf, 1) if fm else newf + ' ' + cmd
    if 'FNFUZZ_FAULT=' in cmd and typ != 'imp':        # a FAULT only takes effect when imports are interposed: the row must run on the imp ledger
        fe_ = stock.func_of(int(p[1], 16)); iname = impl.get('%x' % fe_[0]) if fe_ else None
        if iname is None: st['FAULT row: no imp ledger row'] += 1; out.append(p[:5] + ['FAULT-NO-IMP-LEDGER-ROW: needs a different method']); continue
        cmd = re.sub(r'(solver_run\.sh )\S+ \S+ ', lambda m_: m_.group(1) + iname + ' imp ', cmd, 1); p = p[:2] + ['imp', iname] + p[4:]
    out.append(p[:4] + [pre + poke + cmd, 'stubfn2' if items else ('fnq-slots-only' if any(' fnq ' in x for x in txt) else 'plain')])
open(sys.argv[5] if len(sys.argv) > 5 else D + '/g5_cmds_stubfn.tsv', 'w').write('\n'.join('\t'.join(x) for x in out) + '\n'); print(dict(st), len(out))
