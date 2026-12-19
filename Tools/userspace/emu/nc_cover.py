#!/usr/bin/env python3
"""nc_cover.py STOCK_MACHO SPEC_DIR CMDS_TSV FUNC_ENTRY_HEX [FUNC_ENTRY_HEX...]  (fork F, Dec 18): block coverage and normal-return check of normal-completion specs, in the emulator.
Runs every command row of CMDS_TSV whose function contains FUNC_ENTRY (full run, SC_FULL+SC_COVER: the run continues past any target to the return), and prints per spec whether it RETURNED to the caller (no fault) and which basic-block leaders
of the function it executed; then the union and the leaders never executed. Leaders = function entry, branch targets and the instruction after a conditional branch (stock disassembly)."""
import sys, os, re, subprocess
here = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, here)
import solve_reach as sr
emit = None
if '--emit' in sys.argv: i_ = sys.argv.index('--emit'); emit = sys.argv[i_ + 1]; del sys.argv[i_:i_ + 2]
STOCK, D, CMDS = sys.argv[1:4]; ents = [int(x, 16) for x in sys.argv[4:]]; erows = []
img = sr.Image(STOCK)
def leaders(e):
    fe = img.func_of(e); lo, hi = fe; ins = img.insns(lo, hi); L = {lo}
    for a, i in ins.items():
        if i.mnemonic.startswith('b') and i.mnemonic not in ('blr', 'bctr', 'bctrl', 'bl', 'bla', 'blrl'):
            try: t = int(i.op_str.split(',')[-1].strip(), 0); (L.add(t) if lo <= t < hi else None)
            except Exception: pass
            if i.mnemonic not in ('b', 'ba'): L.add(a + 4)
    return sorted(x for x in L if x in ins)
for e in ents:
    L = leaders(e); un = set(L); print('== function %x: %d leaders' % (e, len(L)))
    for l in open(CMDS):
        p = l.rstrip('\n').split('\t')
        if len(p) < 5: continue
        fe = img.func_of(int(p[1], 16))
        if not fe or fe[0] != e: continue
        t = '/tmp/_nc_row.tsv'; open(t, 'w').write(l)
        env = dict(os.environ, SC_FULL='1', SC_COVER='1')
        r = subprocess.run([sys.executable, os.path.join(here, 'selfcheck_specs.py'), D, t, STOCK], capture_output=True, text=True, env=env)
        for ln in r.stderr.split('\n'):
            if ln.startswith('COVER'):
                q = ln.split(); seen = {int(x, 16) for x in q[4:]}
                if q[2] == 'returned=True':
                    for b_ in sorted((seen & set(L)) & un): erows.append('\t'.join([p[0], '%x' % b_] + p[2:]))
                un -= seen if q[2] == 'returned=True' else set()
                print('  %s %s %s covers %d/%d' % (q[1], q[2], q[3] if q[3] != 'why=-' else '', len(seen & set(L)), len(L)))
    print('  never executed: %s' % ' '.join('%x' % a for a in sorted(un)))

if emit: open(emit, 'w').write(''.join(r + '\n' for r in erows)); print('wrote %d rows' % len(erows))
