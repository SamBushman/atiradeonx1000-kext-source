#!/usr/bin/env python3
"""proof_extent.py - static check of every ledger row's size against the stock binary (fork H, proof ledger).
For each row of Userspace/<C>/ppc/ledger.tsv: gap = (next function start - addr), the next start being the nearest greater address among the ledger rows and the Mach-O symbols
of the same __text section (end of __text for the last one). Classes: OK (size == gap), PAD (size < gap and every word in the tail [addr+size, next) is a nop / zero / 0x7c0802a6-free padding),
TRUNCATED (size < gap and the tail has real words), OVERLAP (size > gap), NOHEAD. Output: one line per non-OK row + a summary per corpus; --out writes the TSV."""
import argparse, os, struct, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil
STOCK = {'GLEngine': 'gleng_GLEngine', 'GLDriver': 'gld_ATIRadeonX1000GLDriver', 'libGLProgrammability': 'libGLProgrammability.dylib', 'GA': 'ga_ATIRadeonX1000GA', 'VA': 'va_ATIRadeonX1000VADriver', 'libGL': 'libGL.dylib'}
DIR = {'GLEngine': 'GLEngine', 'GLDriver': 'ATIRadeonX1000GLDriver', 'libGLProgrammability': 'libGLProgrammability', 'GA': 'ATIRadeonX1000GA', 'VA': 'ATIRadeonX1000VADriver', 'libGL': 'libGL'}
def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--repo', default='.'); ap.add_argument('--stock-dir', required=True); ap.add_argument('--out')
    a = ap.parse_args(); res = []; summ = collections.OrderedDict()
    for key, d in DIR.items():
        m = machoutil.load(os.path.join(a.stock_dir, STOCK[key]))
        tx = [s for s in m.secs if s['name'] == '__text'][0]; lo, hi = tx['addr'], tx['addr'] + tx['size']
        rows = []
        for l in open(os.path.join(a.repo, 'Userspace', d, 'ppc', 'ledger.tsv')):
            p = l.rstrip('\n').split('\t')
            if len(p) >= 3 and p[0].startswith('0x'): rows.append((int(p[0], 16), int(p[1]), p[2]))
        starts = sorted({r[0] for r in rows} | {s['value'] for s in m.syms if (s['type'] & 0xe) == 0xe and s.get('sect') and lo <= s['value'] < hi})
        import bisect
        cnt = collections.Counter()
        for ad, sz, nm in rows:
            if not (lo <= ad < hi): cnt['OUTSIDE-TEXT'] += 1; continue
            i = bisect.bisect_right(starts, ad); nxt = starts[i] if i < len(starts) else hi
            gap = nxt - ad
            if sz == gap: cls = 'OK'
            elif sz > gap: cls = 'OVERLAP'
            else:
                tail = m.read(ad + sz, gap - sz); words = struct.unpack('>%dI' % (len(tail) // 4), tail[:len(tail) // 4 * 4])
                cls = 'PAD' if all(w in (0, 0x60000000) for w in words) else 'TRUNCATED'
            cnt[cls] += 1
            if cls != 'OK': res.append((key, '0x%x' % ad, nm, sz, gap, cls))
        summ[key] = (len(rows), dict(cnt))
    for k, v in summ.items(): print(k, v)
    if a.out:
        with open(a.out, 'w') as o:
            o.write('#corpus\taddr\tname\tledger_size\tgap_to_next\tclass\n')
            for r in res: o.write('\t'.join(map(str, r)) + '\n')
    print('non-OK rows:', len(res))
if __name__ == '__main__': main()
