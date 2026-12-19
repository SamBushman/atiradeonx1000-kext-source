#!/usr/bin/env python3
"""proof_callee_closure.py -- callee-closure guard for credited rows (fork H, Dec 19, coordinator order).

A row closed by differential evidence is only credited when every INTERNAL direct callee of its stock body is itself in a closed state
(CLOSED states or DEVIATION-TESTED) or is in the mutual set closed by the same run (greatest fixpoint over rows credited together).
Imports (bl into a dyld stub) are excluded: they are bound to the same symbol on both sides. Indirect calls (bctrl) are reported as
INDIRECT counts, not as callees (compared by slot).

usage: proof_callee_closure.py --repo . [--since-commit C] [--rows corpus:function,...] [--out FILE]
  --since-commit C  check only rows whose state is closed now and was not closed at commit C (default: all closed VERIFIED-DIFFERENTIAL rows)
Exit 1 and list the failing rows if any closed row has a callee that is not closed (and not in the mutual set).
Decode resyncs one word after an undecodable word (inline jump tables), the extent is the ledger size (TRUNCATED rows: extent_all.tsv gap).
"""
import sys, os, subprocess, argparse, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil, capstone

CLOSED = ('PROVEN-STATIC', 'PROVEN-SEMANTIC', 'VERIFIED-DIFFERENTIAL', 'DOCUMENTED-DEVIATION', 'INTEGRATION-COVERED')
OKSTATE = CLOSED + ('DEVIATION-TESTED',)
STOCK = os.path.expanduser('~/Documents/ATI-X1900-Decomp/tiger-hd-pull/')
IMG = {'libGLProgrammability': 'libGLProgrammability.dylib', 'GLDriver': 'ATIRadeonX1000GLDriver.bundle.bin', 'GA': 'ATIRadeonX1000GA.plugin.bin',
       'VA': 'ATIRadeonX1000VADriver.bundle.bin', 'GLEngine': 'GLEngine.bundle.bin', 'libGL': 'libGL.dylib'}
md = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32 | capstone.CS_MODE_BIG_ENDIAN)


def load_ledger(text):
    rows = {}
    for l in text.split('\n'):
        q = l.split('\t')
        if len(q) > 5 and not l.startswith('#') and q[2].startswith('0x'):
            rows[(q[0], q[1])] = (int(q[2], 16), int(q[3]), q[5])
    return rows


def extents(repo):
    ex = {}
    p = os.path.join(repo, 'Userspace/proof_inputs/extent_all.tsv')
    if os.path.exists(p):
        for l in open(p):
            q = l.rstrip('\n').split('\t')
            if not l.startswith('#') and len(q) >= 6: ex[(q[0], q[2])] = (int(q[3]), int(q[4]), q[5])
    return ex


def direct_callees(m, addr, size):
    """(callee_addr set, n_indirect, n_decoded_words) with word-resync decode"""
    data = m.read(addr, size)
    out = set(); ind = 0
    for off in range(0, len(data) - 3, 4):
        for i in md.disasm(data[off:off + 4], addr + off):
            if i.mnemonic in ('bl', 'bla'):
                out.add(int(i.op_str, 16))
            elif i.mnemonic in ('bctrl', 'bctrl+', 'bctrl-', 'bcctrl'):
                ind += 1
            elif i.mnemonic == 'b' and i.op_str.startswith('0x'):
                t = int(i.op_str, 16)
                if not (addr <= t < addr + size): out.add(t)   # tail call out of the function
    return out, ind


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--repo', default='.'); ap.add_argument('--since-commit'); ap.add_argument('--rows'); ap.add_argument('--out')
    a = ap.parse_args()
    led = load_ledger(open(os.path.join(a.repo, 'Userspace/PROOF_LEDGER.tsv')).read())
    ex = extents(a.repo)
    byaddr = {(c, v[0]): n for (c, n), v in led.items()}
    if a.rows:
        cand = [tuple(x.split(':', 1)) for x in a.rows.split(',')]
    else:
        old = {}
        if a.since_commit:
            old = load_ledger(subprocess.check_output(['git', '-C', a.repo, 'show', a.since_commit + ':Userspace/PROOF_LEDGER.tsv']).decode())
        cand = [k for k, v in led.items() if v[2] == 'VERIFIED-DIFFERENTIAL' and (not a.since_commit or old.get(k, (0, 0, ''))[2] not in CLOSED)]
    imgs = {}
    res = {}
    for k in cand:
        c, n = k
        if c not in IMG: continue
        if c not in imgs: imgs[c] = machoutil.load(STOCK + IMG[c])
        addr, size, st = led[k]
        e = ex.get((c, n))
        if e and e[2] != 'OK': size = max(size, e[1])   # gap_to_next as true-extent bound for TRUNCATED/OVERLAP
        cs, ind = direct_callees(imgs[c], addr, size)
        internal = sorted({byaddr[(c, t)] for t in cs if (c, t) in byaddr and byaddr[(c, t)] != n})
        res[k] = (internal, ind)
    # mutual set: rows in cand are credited together; a callee in cand counts as closed (greatest fixpoint)
    credited = set(cand)
    bad = {}
    changed = True
    live = set(credited)
    while changed:
        changed = False
        for k in list(live):
            internal, ind = res.get(k, ([], 0))
            op = [x for x in internal if not ((k[0], x) in led and (led[(k[0], x)][2] in OKSTATE or (k[0], x) in live))]
            if op:
                live.discard(k); bad[k] = op; changed = True
    lines = []
    for k in cand:
        if k in res:
            internal, ind = res[k]
            lines.append('%s\t%s\t%s\tinternal_callees=%d\tindirect_sites=%d\t%s' % (k[0], k[1], 'FAIL' if k in bad else 'ok', len(internal), res[k][1], ';'.join('%s(%s)' % (x, led.get((k[0], x), (0, 0, '?'))[2]) for x in (bad.get(k) or []))))
    txt = '\n'.join(lines) + '\n'
    if a.out: open(a.out, 'w').write(txt)
    print('rows checked %d, failing %d' % (len(res), len(bad)))
    for l in lines:
        if '\tFAIL\t' in l: print(l)
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
