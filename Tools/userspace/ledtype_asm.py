#!/usr/bin/env python3
"""ledtype_asm.py STOCK.dis LEDGER.tsv... : rows whose ledger return class is not 'd' although every `blr` of the stock function is preceded (through epilogue restores) by a write to f1."""
import sys, re, os
seq = {}
for l in open(sys.argv[1], errors='replace'):
    m = re.match(r'([0-9a-f]{8})\t(\S+)\s*(.*)', l)
    if m: seq[int(m.group(1), 16)] = (m.group(2), m.group(3).strip())
FPW = re.compile(r'^(lfd|lfs|lfdx|lfsx|fmr|fadd|fadds|fsub|fsubs|fmul|fmuls|fdiv|fdivs|fmadd|fmadds|fmsub|fmsubs|fnmadd|fnmsub|fneg|fabs|fsel|frsp|fctiwz|fcfid|fres|frsqrte|fnabs)$')
EPI = re.compile(r'^(mtspr|mtlr|mtctr|nop|lwz|lmw|addi|lfd|lfs|ori|or)$')
def f1ret(addr, size):
    blrs = [a for a in range(addr, addr + size, 4) if seq.get(a, ('',))[0] == 'blr']
    if not blrs: return None
    ok = 0
    for b in blrs:
        a = b - 4; hit = False
        for _ in range(14):
            op, arg = seq.get(a, ('', ''))
            if op in ('b', 'bl', 'bc', 'beq', 'bne', 'blt', 'bgt', 'ble', 'bge', 'bctr', 'blr') or a < addr: break
            dst = arg.split(',')[0].strip()
            if FPW.match(op) and dst == 'f1': hit = True; break
            if FPW.match(op) and not re.match(r'^f(1[4-9]|2\d|3[01])$', dst): pass
            a -= 4
        ok += hit
    return ok, len(blrs)
for lf in sys.argv[2:]:
    bad = []; n = 0
    for l in open(lf, errors='replace'):
        f = l.rstrip('\n').split('\t')
        if l.startswith('#') or len(f) < 7: continue
        try: a = int(f[2], 16)
        except: continue
        n += 1; r = f1ret(a, int(f[4]))
        if r and r[0] == r[1] and f[6] != 'd': bad.append((f[1], f[2], f[6], '%d/%d blr' % r))
    print('%s: %d rows, %d rows not typed d whose every blr is preceded by an f1 write' % (os.path.basename(lf), n, len(bad)))
    for b in bad: print('   ', *b)
