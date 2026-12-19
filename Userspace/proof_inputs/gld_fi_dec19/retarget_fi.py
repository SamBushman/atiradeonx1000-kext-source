#!/usr/bin/env python3
"""retarget_fi.py NMFILE TAG HEADDIR [OUTDIR]  (HEADDIR = the rung3 build dir that CONTAINS gld_link, e.g. ~/rung3/gld_1d4ef550)  (fork F, Dec 19)
Re-point the fi01/fi02/fi03 forced-arm + coverage rows at another rebuilt GLDriver image (e.g. head3xx d8246b31 = ~/rung3/gld_4d488007/gld_link/ATIRadeonX1000GLDriver_renamed).
NMFILE = `nm` (or `nm -n`) output of THAT image: lines `ADDR T name`. Only the head addresses change; stock addresses and all specs are unchanged.
Reads the f358 ledgers/data/cmds in this directory, writes fi_gld_ledger_{f358,rot}_TAG.tsv (sc is image-independent, reused), fi_sib_ledger_*_TAG.tsv, fi_gld_TAG.data and fi_cmds_{TAG,rot_TAG}.tsv / fisib_cmds_{TAG,rot_TAG}.tsv with the image path gld_f358 -> HEADDIR."""
import sys, re, os
nm, tag, headdir = sys.argv[1:4]; out = sys.argv[4] if len(sys.argv) > 4 else '.'
sym = {}
for l in open(nm):
    t = l.split()
    if len(t) >= 3 and re.fullmatch(r'[0-9a-fA-F]{6,8}', t[0]): sym.setdefault(t[2].lstrip('_') if False else t[2], int(t[0], 16))
def find(prefix):
    c = [(n, a) for n, a in sym.items() if n == prefix or n.lstrip('_') == prefix or re.fullmatch(r'_?' + re.escape(prefix) + r'(_[0-9a-f]{5,8})?', n)]
    if len(c) != 1: sys.exit('symbol %s: %d candidates %s' % (prefix, len(c), c))
    return c[0][1]
A = {k: find(k) for k in ('gldAllocVertexBuffer', 'fragmentInstructionToIL', 'fpilTranslateSource', 'fpilTranslateSourceWithSwizzle', 'fpilEmitEmptyProgram')}
flag = find('fragmentOpcodeInfoFlagMask'); tbl = find('fragmentOpcodeInfoTable')
print({k: '%x' % v for k, v in A.items()}, 'flag %x tbl %x' % (flag, tbl))
def rl(fn, repl):
    s = open(fn).read()
    for a, b in repl: s = s.replace(a, b)
    return s
def led(fn, ofn, m):
    L = []
    for l in open(fn):
        t = l.rstrip('\n').split('\t')
        if t[0] == '#anchor': t[3] = '%x' % A['gldAllocVertexBuffer'] if 'rot' not in fn or True else t[3]
        elif t[0] in m: t[3] = '%x' % m[t[0]]
        L.append('\t'.join(t))
    open(os.path.join(out, ofn), 'w').write('\n'.join(L) + '\n')
led('fi_gld_ledger_f358.tsv', 'fi_gld_ledger_f358_%s.tsv' % tag, {'fi01': A['fragmentInstructionToIL']})
led('fi_gld_ledger_rot.tsv', 'fi_gld_ledger_rot_%s.tsv' % tag, {'fi01': A['fpilEmitEmptyProgram']})
led('fi_sib_ledger_f358.tsv', 'fi_sib_ledger_f358_%s.tsv' % tag, {'fi02': A['fpilTranslateSource'], 'fi03': A['fpilTranslateSourceWithSwizzle']})
led('fi_sib_ledger_rot.tsv', 'fi_sib_ledger_rot_%s.tsv' % tag, {'fi02': A['fpilTranslateSourceWithSwizzle'], 'fi03': A['fpilTranslateSource']})
open(os.path.join(out, 'fi_gld_%s.data' % tag), 'w').write('FIFLAG\t1db344\t%x\nFIOP47\t1db0a4\t%x\nFIOP7E\t1db414\t%x\n' % (flag, tbl + 0x47 * 16, tbl + 0x7e * 16))
for src, dst in (('fi_cmds_f358.tsv', 'fi_cmds_%s.tsv'), ('fi_cmds_rot.tsv', 'fi_cmds_rot_%s.tsv'), ('fisib_cmds_f358.tsv', 'fisib_cmds_%s.tsv'), ('fisib_cmds_rot.tsv', 'fisib_cmds_rot_%s.tsv')):
    s = rl(src, [('gld_f358', 'gld_%s' % tag), ('fi_gld_f358.data', 'fi_gld_%s.data' % tag), ('ledger_f358.tsv', 'ledger_f358_%s.tsv' % tag), ('ledger_rot.tsv', 'ledger_rot_%s.tsv' % tag)])
    s = s.replace('~/rung3/gld_%s/' % tag, '%s/' % headdir.rstrip('/'))
    open(os.path.join(out, dst % tag), 'w').write(s)
print('wrote', tag)
