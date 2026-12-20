"""Exact PPC970 FP arithmetic model (finite operands via Fractions; IEEE specials by hand). ops: fadd fsub fmul fdiv fmadd fmsub fnmadd fnmsub (+ 's' single forms) fsqrt(s) frsp.
Single forms: operands are used as full doubles (NOT pre-rounded to single), the exact result is rounded once to 24 bits (G5 behaviour to be validated against native_fp.txt).
rm: 0 nearest-even, 1 toward zero, 2 +inf, 3 -inf. Returns result bits (64) or None when the case is not modelled."""
import struct
from fractions import Fraction as Fr
from fpmodel import dbl, bits, to_fr
QNAN = 0x7ff8000000000000
def isnan(b): return (b >> 52) & 0x7ff == 0x7ff and b & 0xfffffffffffff
def isinf(b): return (b >> 52) & 0x7ff == 0x7ff and not (b & 0xfffffffffffff)
def iszero(b): return b & 0x7fffffffffffffff == 0
def sign(b): return b >> 63
def qn(b): return b | 0x0008000000000000
def rnd(x, mant, emin, emax, rm, zsign):
    """x Fraction (non-zero) -> bits of double holding the rounded value (mant 24 or 53)"""
    if x == 0: return zsign << 63
    s = 1 if x < 0 else 0; a = abs(x)
    n, d = a.numerator, a.denominator
    e = n.bit_length() - d.bit_length()
    if Fr(2) ** e > a: e -= 1
    if Fr(2) ** (e + 1) <= a: e += 1
    if e < emin: e = emin
    q = Fr(2) ** (e - (mant - 1)); k = a / q; fl = k.numerator // k.denominator; rem = k - fl
    if rm == 0: up = rem > Fr(1, 2) or (rem == Fr(1, 2) and fl & 1)
    elif rm == 1: up = False
    elif rm == 2: up = (s == 0 and rem > 0)
    else: up = (s == 1 and rem > 0)
    v = (fl + (1 if up else 0)) * q
    if v >= Fr(2) ** (emax + 1):   # overflow
        if rm == 0 or (rm == 2 and s == 0) or (rm == 3 and s == 1): return (s << 63) | 0x7ff0000000000000
        return (s << 63) | (0x7fefffffffffffff if mant == 53 else 0x47efffffe0000000)
    if v == 0: return s << 63
    en = v.numerator.bit_length() - v.denominator.bit_length()
    if Fr(2) ** en > v: en -= 1
    if Fr(2) ** (en + 1) <= v: en += 1
    if en < -1022:
        m = int(v / Fr(2) ** (-1074)); return (s << 63) | m
    m = int((v / Fr(2) ** en - 1) * (1 << 52)); return (s << 63) | ((en + 1023) << 52) | m
def fin(b): return to_fr(b)
def round_res(x, single, rm, zsign):
    if single is True: return rnd(x, 24, -126, 127, rm, zsign)
    if single == 'sqrt': return rnd(x, 24, -1022, 1023, rm, zsign)
    return rnd(x, 53, -1022, 1023, rm, zsign)
def nan_pick(*ops):
    for o in ops:
        if isnan(o): return qn(o)
    return None
def fp_add(a, b, single, rm, neg_b=False):
    n = nan_pick(a, b)
    if n is not None: return n
    if neg_b: b ^= 1 << 63
    if isinf(a) and isinf(b): return QNAN if sign(a) != sign(b) else a
    if isinf(a): return a
    if isinf(b): return b
    x = fin(a) + fin(b)
    if x == 0:
        z = (sign(a) & sign(b)) if (iszero(a) and iszero(b)) else (1 if rm == 3 else 0)
        if iszero(a) and iszero(b): z = sign(a) & sign(b) if sign(a) == sign(b) else (1 if rm == 3 else 0)
        return z << 63
    return round_res(x, single, rm, 0)
def fp_mul(a, b, single, rm):
    n = nan_pick(a, b)
    if n is not None: return n
    s = sign(a) ^ sign(b)
    if (isinf(a) and iszero(b)) or (isinf(b) and iszero(a)): return QNAN
    if isinf(a) or isinf(b): return (s << 63) | 0x7ff0000000000000
    if iszero(a) or iszero(b): return s << 63
    return round_res(fin(a) * fin(b), single, rm, s)
def fp_div(a, b, single, rm):
    n = nan_pick(a, b)
    if n is not None: return n
    s = sign(a) ^ sign(b)
    if (iszero(a) and iszero(b)) or (isinf(a) and isinf(b)): return QNAN
    if iszero(b): return (s << 63) | 0x7ff0000000000000
    if isinf(a): return (s << 63) | 0x7ff0000000000000
    if isinf(b) or iszero(a): return s << 63
    return round_res(fin(a) / fin(b), single, rm, s)
def fp_madd(a, c, b, single, rm, negp, negs):
    """result = (a*c) +/- b ; negp negates the whole result (fnmadd/fnmsub); negs: subtract b"""
    n = nan_pick(a, b, c)
    if n is not None: return n
    if (isinf(a) and iszero(c)) or (isinf(c) and iszero(a)): return QNAN
    bb = b ^ ((1 << 63) if negs else 0)
    pinf = isinf(a) or isinf(c); ps = sign(a) ^ sign(c)
    if pinf and isinf(bb) and ps != sign(bb): return QNAN
    if pinf: r = (ps << 63) | 0x7ff0000000000000
    elif isinf(bb): r = bb
    else:
        p = fin(a) * fin(c); x = p + fin(bb)
        if x == 0:
            if (iszero(a) or iszero(c)) and iszero(bb): z = (ps & sign(bb)) if ps == sign(bb) else (1 if rm == 3 else 0)
            else: z = 1 if rm == 3 else 0
            r = z << 63
        else: r = round_res(x, single, rm, 0)
    if negp and not isnan(r): r ^= 1 << 63
    return r
def isqrt_round(x, single, rm):
    from math import isqrt
    # x Fraction > 0: sqrt rounded to 24/53 bits
    mant = 24 if single else 53
    n, d = x.numerator, x.denominator
    # scale to get >= mant+3 bits: sqrt(n/d) = sqrt(n*d)/d
    sh = 2 * (mant + 4) + 2 * max(0, (d.bit_length() - n.bit_length()) // 2 + 2) if False else 0
    N = n * d; k = 0
    while (N << (2 * k)).bit_length() < 2 * (mant + 6): k += 1
    r = isqrt(N << (2 * k)); exact = (r * r == N << (2 * k))
    val = Fr(r, d * (1 << k))
    if not exact: val += Fr(1, d * (1 << k)) / 4   # sticky: slightly above floor, below next
    return round_res(val, single, rm, 0)
def fp_sqrt(b, single, rm):
    if isnan(b): return qn(b)
    if iszero(b): return b
    if sign(b): return QNAN
    if isinf(b): return b
    return isqrt_round(fin(b), 'sqrt' if single else False, rm)
def fp_frsp(b, rm):
    if isnan(b): return qn(b)
    if isinf(b) or iszero(b): return b
    return round_res(fin(b), True, rm, sign(b))
def model(op, rm, ops):
    r = _model(op, rm, ops)
    if r is not None and op in ('fadds','fsubs','fmuls','fdivs','fmadds','fmsubs','fnmadds','fnmsubs','fsqrts') and isnan(r): r &= ~0x1fffffff
    return r
def _model(op, rm, ops):
    s = op.endswith('s') and op not in ('fabs',) and op != 'fmuls' or op in ('fmuls',)
    single = op in ('fadds', 'fsubs', 'fmuls', 'fdivs', 'fmadds', 'fmsubs', 'fnmadds', 'fnmsubs', 'fsqrts')
    base = op[:-1] if single else op
    if base == 'fadd': return fp_add(ops[0], ops[1], single, rm)
    if base == 'fsub': return fp_add(ops[0], ops[1], single, rm, True)
    if base == 'fmul': return fp_mul(ops[0], ops[1], single, rm)   # ops: a, c
    if base == 'fdiv': return fp_div(ops[0], ops[1], single, rm)
    if base == 'fmadd': return fp_madd(ops[0], ops[1], ops[2], single, rm, False, False)
    if base == 'fmsub': return fp_madd(ops[0], ops[1], ops[2], single, rm, False, True)
    if base == 'fnmadd': return fp_madd(ops[0], ops[1], ops[2], single, rm, True, False)
    if base == 'fnmsub': return fp_madd(ops[0], ops[1], ops[2], single, rm, True, True)
    if base == 'fsqrt': return fp_sqrt(ops[1], single, rm)
    if op == 'frsp': return fp_frsp(ops[1], rm)
    if op == 'fres': return fres_est(ops[1], rm)
    if op == 'frsqrte': return frsqrte_est(ops[1])
    return None

# ---- reciprocal / reciprocal-sqrt estimates (tables derived from a native sweep, fpsweep.c on the G5, Dec 20)
import json as _json, os as _os
_T = _json.load(open(_os.path.join(_os.path.dirname(_os.path.abspath(__file__)), 'fpest_tables.json')))
def _norm(b):
    """sign, effective biased exponent (may be <= 0 for denormals), 52-bit mantissa field of the normalised value"""
    s = b >> 63; e = (b >> 52) & 0x7ff; m = b & 0xfffffffffffff
    if e == 0:
        sh = 53 - m.bit_length(); m = (m << sh) & 0xfffffffffffff if False else ((m << sh) & 0xfffffffffffff); e = 1 - sh
        return s, e, m
    return s, e, m
def fres_est(b, rm=0):
    if isnan(b): return qn(b)
    s = b >> 63
    if iszero(b): return (s << 63) | 0x7ff0000000000000
    if isinf(b): return s << 63
    s, e, m = _norm(b)
    re = 0x7fd - e
    v = Fr((1 << 52) | _T['fres'][m >> 45]) * Fr(2) ** (re - 1075)       # table estimate, then rounded like a single result (denormal / overflow / zero by rm)
    if s: v = -v
    return round_res(v, True, rm, s)
def frsqrte_est(b):
    if isnan(b): return qn(b)
    if iszero(b): return (b & (1 << 63)) | 0x7ff0000000000000
    if b >> 63: return QNAN
    if isinf(b): return 0
    s, e, m = _norm(b)
    re = 0x3fe - ((e - 0x3ff) >> 1)
    return (re << 52) | _T['frsqrte'][e & 1][m >> 48]
