#!/usr/bin/env python3
"""gen_d15_tests.py OUTDIR (fork F, Dec 18): documented-behaviour (D15) test specs for TGenericLinker::getActiveUniform / getActiveAttrib.
Writes OUTDIR/specs/d15_<case>.spec, OUTDIR/expect.tsv (case, func, idx, bufSize, expected r3/len/size/type/str, class), OUTDIR/d15_cmds.tsv.
Out cell OUTS (share): +0 marker 0x0badf00d, +4 length, +8 size, +0xc type (each pre-set 0xdeadbeef), +0x10 64-byte name buffer pre-filled '~'."""
import sys, os
U, A = 'TGenericLinker__getActiveUniform', 'TGenericLinker__getActiveAttrib'
FLT, V2, V3, V4 = 0x1406, 0x8b50, 0x8b51, 0x8b52
UNT = dict(len=0xdeadbeef, size=0xdeadbeef, type=0xdeadbeef, str='~' * 64)
def bind(name, typ, aidx, size=1, nxt=None):
    f = ['  str 0x8 %s' % name, '  set 0x10 %d' % len(name), '  set 0x1c %d' % size, '  set 0x20 %d' % aidx, '  u16 0x24 0x%x 0x%x' % (typ, typ)]
    if nxt: f.insert(0, '  ptr 0x0 %s' % nxt)
    return f
def mk(case, func, binds, kind, idx, buf, nulls=(), exp=None, cls='doc'):
    """binds = [(name, type, size)] in active-index order; kind u|a"""
    L = ['# %s: documented-behaviour (D15) case (fork F Dec 18); %s idx=%d bufSize=%d nulls=%s' % (case, func, idx, buf, ','.join(nulls) or '-'),
         'type OUTS 0x60 share', '  set 0x0 0x0badf00d', '  set 0x4 0xdeadbeef', '  set 0x8 0xdeadbeef', '  set 0xc 0xdeadbeef'] + ['  set 0x%x 0x7e7e7e7e' % (0x10 + 4 * i) for i in range(16)]
    for i, (n, t, s) in enumerate(binds):
        L += ['type B%d 0x40' % i] + bind(n, t, i, s, 'B%d' % (i + 1) if i + 1 < len(binds) else None)
    L += ['type TBL 0x40']
    if binds: L += ['  ptr 0x%x B0' % (0x14 if kind == 'u' else 0xc), '  set 0x%x %d' % (0x20 if kind == 'u' else 0x1c, len(binds))]
    L += ['type LNK 0x10', '  ptr 0x4 TBL', 'func %s' % func, '  arg 0 ptr LNK', '  arg 1 pick %d' % idx, '  arg 2 pick %d' % buf]
    for k, (nm, off) in enumerate((('len', 4), ('size', 8), ('type', 0xc))):
        L.append('  arg %d pick 0' % (3 + k) if nm in nulls else '  arg %d ptr OUTS 100 +0x%x' % (3 + k, off))
    L.append('  arg 6 ptr OUTS 100 +0x10')
    open(OUT + '/specs/d15_%s.spec' % case, 'w').write('\n'.join(L) + '\n')
    e = dict(UNT); e.update(exp or {}); EXP.append((case, func, idx, buf, e, cls))
def ex(r3, ln=None, size=None, typ=None, s=None):
    e = dict(r3=r3)
    if ln is not None: e['len'] = ln
    if size is not None: e['size'] = size
    if typ is not None: e['type'] = typ
    if s is not None: e['str'] = s
    return e
def main():
    global OUT, EXP
    OUT = sys.argv[1]; EXP = []; os.makedirs(OUT + '/specs', exist_ok=True)
    M23 = [('m._bk2c0', V3, 1), ('m._bk2c1', V3, 1)]; T23 = 0x8b65
    ARR = [('m[0]._bk2c0', V3, 1), ('m[0]._bk2c1', V3, 1), ('m[1]._bk2c0', V3, 1), ('m[1]._bk2c1', V3, 1)]
    CNT = [('a', FLT, 1)] + [('m._bk2c0', V3, 1), ('m._bk2c1', V3, 1)] + [('z', FLT, 1)]
    mk('u_mat23', U, M23, 'u', 0, 64, exp=ex(1, 1, 1, T23, 'm'))
    mk('u_mat23_idx1', U, M23, 'u', 1, 64, exp=ex(0), cls='early-exit')
    mk('u_arr2', U, ARR, 'u', 0, 64, exp=ex(1, 4, 2, T23, 'm[0]'))
    mk('u_arr2_idx1', U, ARR, 'u', 1, 64, exp=ex(0), cls='early-exit')
    mk('u_count1', U, CNT, 'u', 1, 64, exp=ex(1, 1, 1, T23, 'm'))
    mk('u_count2', U, CNT, 'u', 2, 64, exp=ex(1, 1, 1, FLT, 'z'))
    mk('u_count3', U, CNT, 'u', 3, 64, exp=ex(0), cls='early-exit')
    mk('u_buf0', U, M23, 'u', 0, 0, exp=ex(1, 0, 1, T23))
    mk('u_trunc_arr_b1', U, ARR, 'u', 0, 1, exp=ex(1, 0, 2, T23, ''))
    mk('u_trunc_arr_b3', U, ARR, 'u', 0, 3, exp=ex(1, 1, 2, T23, 'm'))
    mk('u_trunc_arr_b4', U, ARR, 'u', 0, 4, exp=ex(1, 1, 2, T23, 'm'))
    mk('u_trunc_arr_b5', U, ARR, 'u', 0, 5, exp=ex(1, 4, 2, T23, 'm[0]'))
    mk('u_nullen', U, M23, 'u', 0, 64, nulls=('len',), exp=ex(1, None, 1, T23, 'm'))
    mk('u_nullsize', U, M23, 'u', 0, 64, nulls=('size',), exp=ex(1, 1, None, T23, 'm'))
    mk('u_nulltype', U, M23, 'u', 0, 64, nulls=('type',), exp=ex(1, 1, 1, None, 'm'))
    mk('u_plain', U, [('a', FLT, 1)], 'u', 0, 64, exp=ex(1, 1, 1, FLT, 'a'), cls='stock-equal')
    mk('u_empty', U, [], 'u', 0, 64, exp=ex(0), cls='stock-equal')
    AM = [('_bka3_mm_0', V4, 1), ('_bka3_mm_1', V4, 1), ('_bka3_mm_2', V4, 1)]; T34 = 0x8b68
    mk('a_mat34', A, AM, 'a', 0, 64, exp=ex(1, 2, 1, T34, 'mm'))
    mk('a_mat34_idx1', A, AM, 'a', 1, 64, exp=ex(0), cls='early-exit')
    ACNT = [('p', V2, 1)] + AM + [('q', V2, 1)]
    mk('a_count1', A, ACNT, 'a', 1, 64, exp=ex(1, 2, 1, T34, 'mm'))
    mk('a_count2', A, ACNT, 'a', 2, 64, exp=ex(1, 1, 1, V2, 'q'))
    mk('a_trunc_b2', A, AM, 'a', 0, 2, exp=ex(1, 1, 1, T34, 'm'))
    mk('a_buf0', A, AM, 'a', 0, 0, exp=ex(1, 0, 1, T34))
    mk('a_nulls', A, AM, 'a', 0, 64, nulls=('len', 'size', 'type'), exp=ex(1, None, None, None, 'mm'))
    mk('a_plain', A, [('p', V2, 1)], 'a', 0, 64, exp=ex(1, 1, 1, V2, 'p'), cls='stock-equal')
    mk('a_plain_b1', A, [('p', V2, 1)], 'a', 0, 1, exp=ex(1, 1, 1, V2, ''), cls='stock-equal')
    mk('a_empty', A, [], 'a', 0, 64, exp=ex(0), cls='stock-equal')
    with open(OUT + '/expect.tsv', 'w') as f, open(OUT + '/d15_cmds.tsv', 'w') as g:
        f.write('#case\tfunc\tidx\tbufsize\tclass\texpected(r3,len,size,type,str)\n')
        for case, func, idx, buf, e, cls in EXP:
            f.write('%s\t%s\t%d\t%d\t%s\t%s\n' % (case, func, idx, buf, cls, ';'.join('%s=%s' % (k, (hex(v) if isinstance(v, int) else repr(v))) for k, v in e.items())))
            for mode in ('real', 'sc'):
                g.write('%s\t%s\t%s\t%s\tFNFUZZ_BIN=~/rung3/g181_g1/fnfuzz_stubfn_cov8 FNFUZZ_VERBOSE=1 FNFUZZ_DUMPTRIAL=0 FNFUZZ_DUMPARENA=$HOME/rung3/fnf_F/d_solver/out/d15_%s.%s sh ~/rung3/fnf_F/solver_run_h354.sh %s rz d15_%s.spec - 5 %s\t%s\n' % (case, func, 'rz', mode, case, mode, func, case, mode, cls))
main()
