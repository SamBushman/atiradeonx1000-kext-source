#!/usr/bin/env python3
"""rep_cov.py : emulator prediction of leader coverage for the fr_rep_* specs on the STOCK glprog image (selfcheck_specs, SC_COVER/SC_FULL)."""
import subprocess, os, re, sys, glob
E = os.path.expanduser('~/wt_perf_p2/Tools/userspace/emu')
G = os.path.expanduser('~/Documents/ATI-X1900-Decomp/tiger-hd-pull/libGLProgrammability.dylib')
L = [int(x, 16) for x in '97c10548,97c10594,97c105a8,97c105b0,97c105c0,97c105c8,97c105e8,97c105f0,97c105fc,97c10604,97c10614,97c10620,97c10628,97c10630,97c10638,97c10640,97c106ac,97c106b0'.split(',')]
env = dict(os.environ, SC_COVER='1', SC_FULL='1', SC_MAXINS='3000000')
D = os.path.dirname(os.path.abspath(__file__)); union = set()
for sp in sorted(glob.glob(D + '/fr_rep_*.spec')):
    b = os.path.basename(sp)
    t = open(sp).read().replace('func _RepifyConstantLoopSimple', 'type RPA 0x100\nfunc _RepifyConstantLoopSimple')   # emulator-only: forced calloc/malloc nodes (a real run has a real allocator)
    open(D + '/_emu.spec', 'w').write(t)
    FA = ','.join('%s:%d:*RPA' % (f, i) for f in ('calloc', 'malloc', 'realloc') for i in range(1, 9))
    open(D + '/_one.tsv', 'w').write("_Repify\t97c10548\timp\t_Repify\tFNFUZZ_FAULT='%s' solver_run.sh _RepifyConstantLoopSimple imp _emu.spec - 100\n" % FA)
    p = subprocess.run([sys.executable, E + '/selfcheck_specs.py', D, D + '/_one.tsv', G], capture_output=True, text=True, env=env)
    out = p.stdout + p.stderr
    m = re.search(r'^COVER (\S+) returned=(\S+) why=(\S+) ?(.*)$', out, re.M)
    if not m: print('NOCOVER', b, out[-200:]); continue
    seen = set(int(x, 16) for x in m.group(4).split() if re.fullmatch(r'[0-9a-f]+', x)) & set(L)
    union |= seen; print('%-26s returned=%s why=%s hit %d/18' % (b, m.group(2), m.group(3), len(seen)))
print('UNION %d/18 unhit: %s' % (len(union), ' '.join('%x' % x for x in L if x not in union)))
