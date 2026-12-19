#!/usr/bin/env python3
"""d15_emu.py IMAGE SPECDIR EXPECT_TSV [--wrong] : run every d15 case in unicorn on IMAGE (head354 sbs, or the stock Mach-O) and check the documented expectation (fork F, Dec 18).
Prediction only; the real evidence is the G5 run (check_d15_dumps.py). --wrong mutates each expectation (type+1, size+1, len+1) and must FAIL every case with a written out-cell."""
import sys, os, re, io, contextlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import selfcheck_specs as sc, solve_reach as sr
def parse_out(line):
    m = re.match(r"OUT \S+ r3=(\w+) len=(\w+) size=(\w+) type=(\w+) str=b'(.*)'", line)
    return dict(r3=int(m.group(1), 16) & 1 if int(m.group(1), 16) in (0, 1) else int(m.group(1), 16), len=int(m.group(2), 16), size=int(m.group(3), 16), type=int(m.group(4), 16), str=m.group(5)) if m else None
def check(got, exp, wrong=False):
    bad = []
    for k, v in exp.items():
        if wrong and k in ('type', 'size', 'len') and v != 0xdeadbeef: v += 1
        if wrong and k == 'r3': v ^= 1
        if wrong and k == 'str' and not v.startswith('~'): v += 'X'
        if got[k] != v: bad.append('%s got %r want %r' % (k, got[k], v))
    return bad
def parse_exp(s):
    e = {}
    for it in s.split(';'):
        k, v = it.split('=', 1); e[k] = int(v, 0) if k != 'str' else eval(v)
    return e
def main():
    img_p, D, expf = sys.argv[1:4]; wrong = '--wrong' in sys.argv
    img = sr.Image(img_p); byname = {}
    for a, n in img.syms.items(): byname.setdefault(n.lstrip('_'), a)
    os.environ['SC_OUTDUMP'] = '0badf00d'; ok = bad_n = 0
    for l in open(expf):
        if l.startswith('#'): continue
        case, func, idx, buf, cls, e = l.rstrip('\n').split('\t'); e = parse_exp(e)
        ent = next((a for a, n in img.syms.items() if ('15getActiveAttrib' in n if 'Attrib' in func else '16getActiveUniform' in n)), None) or byname.get(func)
        if ent is None: print(case, 'NO-SYMBOL'); continue
        cap = io.StringIO()
        with contextlib.redirect_stderr(cap): sc.run('%s/specs/d15_%s.spec' % (D, case), 'x', img, ent, 0xffffffff, None)
        out = [x for x in cap.getvalue().splitlines() if x.startswith('OUT')]
        got = parse_out(out[0]) if out else None
        if not got: print('%-18s NO-OUT %s' % (case, cap.getvalue()[-80:].strip())); bad_n += 1; continue
        b = check(got, e, wrong); print('%-18s %s %s' % (case, 'PASS' if not b else 'FAIL', '; '.join(b)))
        ok += not b; bad_n += bool(b)
    print('pass=%d fail=%d' % (ok, bad_n))
if __name__ == "__main__": main()
