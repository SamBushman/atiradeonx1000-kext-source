#!/usr/bin/env python3
# fragmentInstructionToIL (GLDriver stock 0x46e90, true extent 7952 B) graph specs (fork F, Dec 19). translator = 0x38-byte object (fpilCreateTranslator layout) + program with instruction records.
import sys
# record layout (8-byte units): rec = [word0 (opcode<<18 | nops<<29), word1 (flags), dst(+8: word, +0xc), src0(+0x10: word,+0x14), src1 (+0x18), src2 (+0x20) ...]
def rec(opcode, nops, w1=0, dst=(0, 0), srcs=()):
    w = [(opcode << 18) | (nops << 29), w1, dst[0], dst[1]]
    for s in srcs: w += [s[0], s[1]]
    return w
def spec(name, doc, recs, tflags=0, tbase=0x10, extra=''):
    flat = []
    for r in recs: flat += r
    ra = 0xa0
    s = '# fragmentInstructionToIL (stock GLDriver 0x46e90) %s (fork F, Dec 19): %s\n' % (name, doc)
    s += 'type FIAUX 0x24\ntype FITOK 0x200\ntype FIMAL 0x400\n'
    s += 'type FIPROG 0x400\n  set 0x50 0x%x\n  set 0x54 0x%x\n' % (len(recs), ra // 8)
    for i, w in enumerate(flat): s += '  set 0x%x 0x%x\n' % (ra + 4 * i, w)
    s += extra
    s += 'type FITR 0x40 share\n  ptr 0x0 FIPROG\n  set 0x4 0xffffffff\n  set 0x8 0xffffffff\n  set 0x14 0x%x\n  set 0x20 0x%x\n  ptr 0x34 FIAUX\n  ptr 0x28 FITOK\n  set 0x30 0x80\n' % (tflags, tbase)
    s += 'func fragmentInstructionToIL\n  gptr @TR FITR 100\n  gwatchp @TR 0x28 0 32\n  gwatchp @TR - 0x20 2\n  gwatchp @TR - 0x2c 2\n  arg 0 ptr FITR\n'
    open('fr_fi_%s.spec' % name, 'w').write(s)
TMP = (0x800000, 0)     # source kind 0x800000 = temp register (index in ushort at +6)
DST = (0, 0)
spec('a', 'class 1 opcode 0x01, 2 temp sources', [rec(0x01, 2, 0, DST, [TMP, TMP])])

# ---- random candidate generator (seeded) + greedy selection is done by Tools/userspace/emu/fi_cov.py output; rows: python3 gen_fi.py rand SEED N DIR
import random
def cand(rng):
    nrec = rng.choice([1, 1, 1, 2, 2, 3])
    recs = []
    for _ in range(nrec):
        op = rng.choice([0x1f, 0x20, 0x22, 0x22, 0x23, 0x26, 0x31, 0x36, 0x39, 0x3a, 0x40, 0x4d, 0x08, 0x09, 0x0a, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x0c, 0x0d, 0x0e, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x21, 0x24, 0x25, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f, 0x32, 0x33, 0x34, 0x35, 0x38, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x4d, 0x4f, 0x50, 0x51, 0x54, 0x55, 0x57, 0x58, 0x59, 0x5b])
        nops = rng.choice([0, 1, 2, 3])
        w1 = rng.choice([0, 0x100000, 0x10000000, 0x14000000, 0x18000000, 0x1c000000, 0x10100000, 0x00100000])
        dst = (rng.choice([0, 0x2000, 0x2100, 0x4000, 0x4040, 0x8000, 0x8020, 0x10000, 0x1000c, 0x2300, 0x4000 | 0xc0]), rng.choice([0, 1, 2, 3]))
        srcs = []
        for _ in range(3):
            kind = rng.choice([0x800000, 0x800000, 0x1000000, 0x1800000, 0, 0x800000 | 0x8000000, 0x800000 | 0x3000])
            srcs.append((kind | rng.choice([0, 0x1000, 0x2000, 0x3000, 0x20000, 0x60000]) | rng.choice([0, 0, 0x4000, 0x4000, 0x8000000, 0x8000000 | 0x4000, 0x10000000, 0x40000]), rng.choice([0, 0, 1, 2]) << 16 | rng.choice([0, 1, 2])))
        recs.append(rec(op, nops, w1, dst, srcs))
    return recs, rng.choice([0, 0, 0x20000000, 0x20000000]), rng.choice([0x10, 0x20])
if len(sys.argv) > 1 and sys.argv[1] == 'rand':
    import os
    seed, n, d = int(sys.argv[2]), int(sys.argv[3]), sys.argv[4]
    os.makedirs(d, exist_ok=True); rng = random.Random(seed); cwd = os.getcwd(); os.chdir(d); lines = []
    for i in range(n):
        recs, tf, tb = cand(rng)
        spec('r%d_%d' % (seed, i), 'random candidate seed %d #%d' % (seed, i), recs, tflags=tf, tbase=tb)
        lines.append("fragmentInstructionToIL\t46e90\timp\tfragmentInstructionToIL\tsh x/solver_run.sh fragmentInstructionToIL imp fr_fi_r%d_%d.spec - 20\tt" % (seed, i))
    open('emu_cmds.tsv', 'w').write('\n'.join(lines) + '\n')
