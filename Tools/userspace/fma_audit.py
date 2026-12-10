#!/usr/bin/env python3
"""fma_audit.py CORPUS_LEDGER.tsv STOCK_IMAGE REBUILT_IMAGE REBUILT.nm  - issue #244 static audit: per function, the number of fused multiply-add instructions of each
kind (fmadd/fmadds/fmsub/fmsubs/fnmadd/fnmadds/fnmsub/fnmsubs) in the stock and in the rebuilt image.

gcc contracts a*b+c into one fused instruction only when the multiply and its add/sub sit in the same basic block, and decides WHICH product of a*b-c*d it fuses by what it
sees in one block; a corpus that holds a product in a temporary assigned in another block rounds that product separately and fuses the other one (last-bit difference).
A mix that differs between the two images is a CANDIDATE for that class (or for a float/double change, #243); a mix that is equal is not proof of equal fusion but the
class cannot be present without a count change unless two products swap (flip). Output: one row per function whose mix differs, plus a summary line; rows whose rebuilt range
could not be resolved (no symbol) are counted separately.

  ledger rows: `0xSTOCKADDR<TAB>SIZE<TAB>name<TAB>part<TAB>status`  (Userspace/<X>/ppc/ledger.tsv); the rebuilt range comes from `nm -n` of the image (function start .. next text symbol).
Capstone (big-endian PPC32) via machoutil, as emu/ppcdis.py does."""
import os, sys, re, struct, collections
here = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, here)
import machoutil, capstone

FPMODE2 = os.environ.get('FPMODE') == '2'
FPMODE3 = os.environ.get('FPMODE') == '3'
FPMODE4 = os.environ.get('FPMODE') == '4'
FUSED = ('fmadd', 'fmadds', 'fmsub', 'fmsubs', 'fnmadd', 'fnmadds', 'fnmsub', 'fnmsubs')
# FPMODE=1 (issue #236/#243 audit): count single-precision arithmetic, double-precision arithmetic, frsp and float->int conversions instead of the fused ops
if os.environ.get('FPMODE') == '1':
    FUSED = ('fadds', 'fsubs', 'fmuls', 'fdivs', 'fsqrts', 'fadd', 'fsub', 'fmul', 'fdiv', 'fsqrt', 'frsp', 'fctiw', 'fctiwz', 'fres', 'frsqrte')
md = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32 | capstone.CS_MODE_BIG_ENDIAN)


def mix(img, addr, size):
    c = collections.Counter()
    try:
        data = img.read(addr, size)
    except Exception:
        return None
    if FPMODE2:
        return mix2(data, addr)
    if FPMODE4:
        return mix4(data, addr)
    if FPMODE3:
        return mix3(data, addr)
    for o in range(0, len(data) - 3, 4):
        for ins in md.disasm(data[o:o + 4], addr + o):
            m = ins.mnemonic.rstrip('.')
            if m in FUSED:
                o = [x.strip() for x in ins.op_str.split(',')]
                # embedded jump-table words (0xFFFFxxxx) decode as DOUBLE-precision FP ops on f31,f31,..; a real `fmadd f31,f31,fX,fY` has the same top 16 bits, so these are counted
                # under a separate key '?mnemonic' (single-precision forms, opcode 59, can never be a jump-table word and are always counted) (#244 dec 9: the old filter hid real f31 accumulators)
                if len(o) >= 2 and o[0] == o[1] == 'f31' and not m.endswith('s'):
                    c['?' + m] += 1
                else:
                    c[m] += 1
    return c


SGL = {'fadds': 1, 'fsubs': 1, 'fmuls': 1, 'fdivs': 1, 'fsqrts': 1, 'fres': 1, 'fmadds': 2, 'fmsubs': 2, 'fnmadds': 2, 'fnmsubs': 2}
DBL = {'fadd': 1, 'fsub': 1, 'fmul': 1, 'fdiv': 1, 'fsqrt': 1, 'fmadd': 2, 'fmsub': 2, 'fnmadd': 2, 'fnmsub': 2}
PAIRABLE = ('fadd', 'fsub', 'fmul', 'fdiv')


def mix2(data, addr):
    """FPMODE=2 (the flop_audit of issue #243/#210, rewritten): S = single-precision arithmetic (fused forms counted twice), D = double-precision arithmetic, frsp.  A pairable double op
    (fadd/fsub/fmul/fdiv) whose result is next consumed by `frsp` is a single-precision operation spelled in two instructions (gcc 7 emits fsub+frsp for int->float, gcc 4 fsubs): for float
    operands a double op rounded once to float is bit-identical to the single op (53 >= 2*24+2), so such a pair is not counted on either side."""
    ins_l = []
    for o in range(0, len(data) - 3, 4):
        for ins in md.disasm(data[o:o + 4], addr + o):
            ops = [x.strip() for x in ins.op_str.split(',')]
            if ins.mnemonic.startswith('f') and len(ops) >= 2 and ops[0] == ops[1] == 'f31' and not ins.mnemonic.rstrip('.').endswith('s'):   # single-precision forms (opcode 59) cannot be jump-table words
                continue
            ins_l.append((ins.mnemonic.rstrip('.'), ops))
    c = collections.Counter(); pend = {}
    def flush(reg):
        if reg in pend:
            c['D'] += 1; del pend[reg]
    for m, ops in ins_l:
        if m == 'frsp' and len(ops) == 2 and ops[1] in pend:
            del pend[ops[1]]; c['pairs'] += 1            # the pair is one logical single-precision op: neither instruction is counted
            continue
        dest = ops[0] if ops and ops[0].startswith('f') else None
        if m in PAIRABLE and dest:
            flush(dest); pend[dest] = 1
        else:
            if m in SGL: c['S'] += SGL[m]
            elif m == 'frsp': c['frsp'] += 1
            elif m in DBL: c['D'] += DBL[m]
            elif m in ('fctiw', 'fctiwz'): c['cvt'] += 1
            if dest: flush(dest)
    for reg in list(pend): flush(reg)
    return c


def mix3(data, addr):
    """FPMODE=3 (#244 dec 9): the fused-op KIND per function: SF = single-precision fused (fmadds family), DF = double fused op whose result is next rounded by `frsp` (a
    single-precision value computed with ONE double fma then rounded again: differs from SF in rare double-rounding cases), DU = double fused op not rounded by a following frsp.
    Jump-table words (all-f31 operands) are skipped.  A SF<->DF swap between stock and rebuilt is a real single/double fusion difference."""
    ins_l = []
    for o in range(0, len(data) - 3, 4):
        for ins in md.disasm(data[o:o + 4], addr + o):
            ops = [x.strip() for x in ins.op_str.split(',')]
            ins_l.append((ins.mnemonic.rstrip('.'), ops))
    c = collections.Counter()
    for i, (m, ops) in enumerate(ins_l):
        if m in ('fmadds', 'fmsubs', 'fnmadds', 'fnmsubs'):
            c['SF'] += 1
        elif m in ('fmadd', 'fmsub', 'fnmadd', 'fnmsub'):
            if len(ops) >= 2 and ops[0] == ops[1] == 'f31' and ops[2] == 'f31':
                continue
            rounded = any(m2 == 'frsp' and len(o2) == 2 and o2[1] == ops[0] for m2, o2 in ins_l[i + 1:i + 6])
            c['DF' if rounded else 'DU'] += 1
    return c

def mix4(data, addr):
    """FPMODE=4 (#243 dec 9): effective precision of every arithmetic op.  S = single op (fadds/fsubs/fmuls/fdivs, fmadds family) OR a double op whose result is rounded to
    single before any other use (next `frsp` / `stfs` of the dest register within 40 instructions: equal to the single op for + - * /); U = double op whose result is not
    rounded (feeds fctiwz, fcmpu, a double store or a call); F = double FUSED op rounded after (double rounding, differs from SF).  A change of S/U/F between stock and
    rebuilt is a single/double difference (`_gleGetFrac`: stock fsubs -> fctiwz, rebuilt fsub -> fctiwz)."""
    ins_l = []
    for o in range(0, len(data) - 3, 4):
        for ins in md.disasm(data[o:o + 4], addr + o):
            ops = [x.strip() for x in ins.op_str.split(',')]
            ins_l.append((ins.mnemonic.rstrip('.'), ops))
    c = collections.Counter()
    single = ('fadds', 'fsubs', 'fmuls', 'fdivs')
    dbl = ('fadd', 'fsub', 'fmul', 'fdiv')
    for i, (m, ops) in enumerate(ins_l):
        if m in single or m in ('fmadds', 'fmsubs', 'fnmadds', 'fnmsubs'):
            c['S'] += 1
        elif m in dbl or m in ('fmadd', 'fmsub', 'fnmadd', 'fnmsub'):
            if len(ops) >= 3 and all(o == 'f31' for o in ops[:3]) and m not in dbl: continue
            d = ops[0]; rounded = False
            for m2, o2 in ins_l[i + 1:i + 40]:
                if m2 == 'frsp' and len(o2) == 2 and o2[1] == d: rounded = True; break
                if m2 in ('stfs', 'stfsx') and o2 and o2[0] == d: rounded = True; break
                if o2 and o2[0] == d and m2 not in ('stfd', 'stfdx', 'stfs', 'stfsx', 'fcmpu', 'fctiwz'): break
            if rounded: c['F' if m in ('fmadd', 'fmsub', 'fnmadd', 'fnmsub') else 'S'] += 1
            else: c['U'] += 1
    return c


def fmt(c):
    if FPMODE4:
        return ' '.join('%s%d' % (k, c[k]) for k in ('S', 'U', 'F') if c[k]) or '-'
    if FPMODE3:
        return ' '.join('%s%d' % (k, c[k]) for k in ('SF', 'DF', 'DU') if c[k]) or '-'
    if FPMODE2:
        return ' '.join('%s%d' % (k, c[k]) for k in ('S', 'D', 'frsp', 'cvt', 'pairs') if c[k]) or '-'
    return ' '.join('%s%d' % (k, c[k]) for k in FUSED + tuple('?' + f for f in FUSED) if c[k]) or '-'


def main():
    led, stock, rebuilt, nm = sys.argv[1:5]
    S = machoutil.load(stock); R = machoutil.load(rebuilt)
    syms = []
    for l in open(nm):
        p = l.split()
        if len(p) == 3 and p[1] in 'tT':
            syms.append((int(p[0], 16), p[2]))
    syms.sort()
    starts = [a for a, _ in syms]
    byname = {}
    for i, (a, n) in enumerate(syms):
        end = syms[i + 1][0] if i + 1 < len(syms) else a + 4
        byname.setdefault(n, (a, end - a))
    rows = same = nosym = 0
    # FMA_TRUE_EXTENT=N (#244 dec 9): a ledger size can end before the stock function does (case tails Ghidra left outside the function body, e.g. glprog _EmulateOp
    # refract case at 0x97c0ed80, reached through the jump table): count the stock up to the next ledger address instead
    nextled = {}
    if os.environ.get('FMA_TRUE_EXTENT'):  # value = max extra bytes taken (1200 covers _EmulateOp; a bigger gap is unledgered functions)
        la = sorted(int(l.split('\t')[0], 16) for l in open(led) if l.startswith('0x'))
        nextled = {a: b for a, b in zip(la, la[1:])}
        maxextra = int(os.environ['FMA_TRUE_EXTENT'])
    for l in open(led):
        p = l.rstrip('\n').split('\t')
        if len(p) < 3 or not p[0].startswith('0x'):
            continue
        sa = int(p[0], 16); sz = int(p[1]); name = p[2]
        if sa in nextled and 0 < nextled[sa] - sa - sz <= maxextra:
            sz = nextled[sa] - sa
        sm = mix(S, sa, sz)
        if sm is None:
            continue
        ent = byname.get(name) or byname.get('_' + name)
        if ent is None:
            if sum(sm.values()):
                nosym += 1
                print('NOSYM\t%s\tstock %s' % (name, fmt(sm)))
            continue
        rm = mix(R, ent[0], ent[1])
        if rm is None:
            continue
        rows += 1
        if sm == rm:
            same += 1
            continue
        print('DIFF\t%s\tstock %s\trebuilt %s' % (name, fmt(sm), fmt(rm)))
    print('# functions compared %d, equal mix %d, differing %d, no rebuilt symbol with fused stock code %d' % (rows, same, rows - same, nosym), file=sys.stderr)


main()
