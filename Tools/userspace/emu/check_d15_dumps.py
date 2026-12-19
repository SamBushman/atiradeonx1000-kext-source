#!/usr/bin/env python3
"""check_d15_dumps.py DUMPDIR EXPECT_TSV [--wrong] [--side R|S] [--mode real|sc] (fork F, Dec 18): check the arena dumps of the G5 d15 runs against the documented expectation.
Dump names: <DUMPDIR>/d15_<case>.<mode>.<func>.<S|R> (FNFUZZ_DUMPARENA prefix = d15_<case>.<mode>; S = stock image, R = rebuilt/copy). The out cell is found by its marker word 0x0badf00d.
r3 is inferred (found = any out field/str changed from the pre-set value); the harness prints r3 only for differing trials.
--wrong mutates the expectations (must FAIL). Without --side: prints R-vs-expectation, S-vs-expectation, and S==R per case."""
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from d15_emu import parse_exp, check
def cell(path):
    d = open(path, 'rb').read(); i = d.find(struct.pack('>I', 0x0badf00d))
    while i >= 0 and i % 4: i = d.find(struct.pack('>I', 0x0badf00d), i + 1)
    if i < 0: return None
    w = struct.unpack('>3I', d[i + 4:i + 16]); s = d[i + 0x10:i + 0x50].split(b'\0')[0].decode('latin1')
    r = dict(len=w[0], size=w[1], type=w[2], str=s)
    r['r3'] = 0 if (w == (0xdeadbeef,) * 3 and s == '~' * 64) else 1
    return r
def main():
    D, expf = sys.argv[1:3]; wrong = '--wrong' in sys.argv; mode = sys.argv[sys.argv.index('--mode') + 1] if '--mode' in sys.argv else 'real'
    tot = dict(R=[0, 0], S=[0, 0]); eq = [0, 0]
    for l in open(expf):
        if l.startswith('#'): continue
        case, func, idx, buf, cls, e = l.rstrip('\n').split('\t'); e = parse_exp(e)
        c = {s: (cell('%s/d15_%s.%s.%s.%s' % (D, case, mode, func, s)) if os.path.exists('%s/d15_%s.%s.%s.%s' % (D, case, mode, func, s)) else None) for s in 'RS'}
        res = []
        for s in 'RS':
            if c[s] is None: res.append('%s=NODUMP' % s); continue
            b = check(c[s], e, wrong); tot[s][bool(b)] += 1; res.append('%s=%s' % (s, 'PASS' if not b else 'FAIL'))
        same = c['R'] is not None and c['S'] is not None and c['R'] == c['S']; eq[not same] += 1
        print('%-18s %-12s %s S==R:%s' % (case, cls, ' '.join(res), same))
    print('R pass/fail %s  S pass/fail %s  S==R equal/differ %s' % (tot['R'], tot['S'], eq))
if __name__ == "__main__": main()
