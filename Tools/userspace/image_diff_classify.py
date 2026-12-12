#!/usr/bin/env python3
"""image_diff_classify.py OLD_DIS NEW_DIS [OUT.tsv] - classify every function that differs between two builds of one image.

OLD_DIS / NEW_DIS are `otool -tV <image>` dumps. Functions are paired by label. A function is 'differing' when its
instruction sequence differs after masking large numbers and symbol names (same masking as image_function_diff.py).
Each differing function is put in exactly one class:
  REGALLOC  the sequence is identical once every register number is masked (only allocation changed)
  MOVES     calls (bl targets, in order) and floating-point instruction multiset unchanged; the remaining multiset delta
            (nop padding removed) is only register copies (or/mr) and branch layout (b, bne...)
  FRAME     calls and FP unchanged; the delta includes stack/spill/frame traffic (stw/lwz/stmw/lmw/addi/mfspr/mtspr/stwu):
            consistent with the r3-tracking local (rr_) or a changed frame, no call and no FP operation changed
  SEMANTIC  the ordered list of call targets or the floating-point mnemonic multiset changed: needs a source-level explanation
The delta column prints the exact multiset delta so each row's reason can be checked."""
import re, sys, os, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from width_audit import load_ours  # noqa: E402

NUM = re.compile(r'0x[0-9a-f]{3,}|[0-9]{4,}')
SYM = re.compile(r'\b(?!r\d+\b|cr\d\b|lr\b|ctr\b|xer\b)[A-Za-z_][A-Za-z_0-9.$]*')
REG = re.compile(r'\b(?:r|f|cr|v)\d+\b')
MOVEOPS = {'or', 'mr', 'ori', 'b', 'beq', 'bne', 'blt', 'bgt', 'ble', 'bge', 'cmpwi', 'cmplwi', 'cmpw', 'cmplw', 'mtcrf', 'mtocrf', 'crxor', 'cror'}
FRAMEOPS = {'stw', 'lwz', 'stmw', 'lmw', 'addi', 'mfspr', 'mtspr', 'stwu', 'addis', 'stb', 'lbz', 'li', 'lis'}


def norm(o):
    return SYM.sub('N', NUM.sub('N', o))


def sig(insns):
    return [(m, norm(o)) for _, m, o in insns]


def resolver(funcs):
    """address -> function label, so `bl 0x2530` (a call to another function of the image) compares by name across builds"""
    return {v[0][0]: k for k, v in funcs.items() if v}


def calls(insns, res):
    """ordered call targets; an address that is not a function label (a dyld stub) is replaced by its first-occurrence index
    inside this function, so two builds compare equal when they call the same stubs in the same pattern"""
    out = []; idx = {}
    for _, m, o in insns:
        if m != 'bl': continue
        t = o.strip()
        if re.fullmatch(r'0x[0-9a-f]+', t):
            v = int(t, 16)
            if v in res: out.append(res[v])
            else: out.append('stub#%d' % idx.setdefault(v, len(idx)))
        else: out.append(re.sub(r'\+\d+.*', '', t) if re.match(r'(save|rest)[FG]P', t) else t)
    return out


def isfp(m):
    return m.startswith('f') or m.startswith('lf') or m.startswith('stf') or m in ('mtfsf', 'mffs')


def main():
    a = [x for x in sys.argv[1:] if not x.startswith('--')]
    old = load_ours(a[0]); new = load_ours(a[1])
    rows = []; r_old = resolver(old); r_new = resolver(new)
    for k in old:
        if k not in new: continue
        s0, s1 = sig(old[k]), sig(new[k])
        if s0 == s1: continue
        r0 = [(m, REG.sub('R', o)) for m, o in s0]; r1 = [(m, REG.sub('R', o)) for m, o in s1]
        c0 = collections.Counter(m for m, _ in s0 if m != 'nop'); c1 = collections.Counter(m for m, _ in s1 if m != 'nop')
        plus = c1 - c0; minus = c0 - c1
        delta = ' '.join(['+%s%d' % (m, v) for m, v in sorted(plus.items())] + ['-%s%d' % (m, v) for m, v in sorted(minus.items())])
        cl0 = [re.sub(r'\+\d+', '', x) for x in calls(old[k], r_old)]; cl1 = [re.sub(r'\+\d+', '', x) for x in calls(new[k], r_new)]
        fp0 = collections.Counter(m for m, _ in s0 if isfp(m)); fp1 = collections.Counter(m for m, _ in s1 if isfp(m))
        # save/restore millicode entry offsets change with how many callee-saved FPRs are used; compare names only
        if r0 == r1: cls = 'REGALLOC'
        elif cl0 != cl1 or fp0 != fp1:
            cls = 'SEMANTIC'
            if cl0 != cl1: delta += ' | calls %d->%d' % (len(cl0), len(cl1))
            if fp0 != fp1: delta += ' | fp %s' % ' '.join(['%+d%s' % (fp1[m] - fp0[m], m) for m in sorted(set(fp0) | set(fp1)) if fp1[m] != fp0[m]])
        else:
            ms = set(plus) | set(minus)
            cls = 'MOVES' if ms <= MOVEOPS else 'FRAME'
        rows.append((k, cls, len(old[k]), len(new[k]), delta))
    cnt = collections.Counter(r[1] for r in rows)
    out = open(a[2], 'w') if len(a) > 2 else sys.stdout
    out.write('# function\tclass\told_insns\tnew_insns\tmnemonic multiset delta (nops excluded)\n')
    for r in sorted(rows, key=lambda r: (r[1], r[0])): out.write('\t'.join(str(x) for x in r) + '\n')
    print('differing functions: %d  %s' % (len(rows), dict(cnt)), file=sys.stderr)


main()
