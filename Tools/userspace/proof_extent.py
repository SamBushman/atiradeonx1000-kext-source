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
    ap = argparse.ArgumentParser(); ap.add_argument('--repo', default='.'); ap.add_argument('--stock-dir', required=True); ap.add_argument('--out'); ap.add_argument('--all-out')
    a = ap.parse_args(); allrows = []; res = []; summ = collections.OrderedDict()
    for key, d in DIR.items():
        m = machoutil.load(os.path.join(a.stock_dir, STOCK[key]))
        tx = [s for s in m.secs if s['name'] == '__text'][0]; lo, hi = tx['addr'], tx['addr'] + tx['size']
        secs = [(s['addr'], s['addr'] + s['size'], s['name']) for s in m.secs if s['size'] and s['name'] not in ('__text',) and not s['name'].startswith(('__data', '__bss', '__const', '__cstring', '__literal', '__la_', '__nl_', '__pointers', '__dyld', '__common', '__class', '__cfstring', '__objc'))]   # other code sections (__textcoal_nt, __StaticInit, __picsymbol_stub...) hold ledger rows too (Dec 16 audit)
        rows = []
        for l in open(os.path.join(a.repo, 'Userspace', d, 'ppc', 'ledger.tsv')):
            p = l.rstrip('\n').split('\t')
            if len(p) >= 3 and p[0].startswith('0x'): rows.append((int(p[0], 16), int(p[1]), p[2]))
        starts = sorted({r[0] for r in rows} | {s['value'] for s in m.syms if (s['type'] & 0xe) == 0xe and s.get('sect') and lo <= s['value'] < hi})
        import bisect
        cnt = collections.Counter()
        for ad, sz, nm in rows:
            slo, shi = lo, hi
            if not (lo <= ad < hi):
                sec = [x for x in secs if x[0] <= ad < x[1]]
                if not sec: cnt['OUTSIDE-ANY-SECTION'] += 1; res.append((key, '0x%x' % ad, nm, sz, 0, 'NOSECTION')); allrows.append(res[-1]); continue
                slo, shi = sec[0][0], sec[0][1]; cnt['OTHER-SECTION:' + sec[0][2]] += 1
            starts2 = [x for x in starts if slo <= x < shi] + [shi]
            i = bisect.bisect_right(starts2, ad); nxt = starts2[i]
            gap = nxt - ad
            if sz == gap: cls = 'OK'
            elif sz > gap: cls = 'OVERLAP'
            else:
                tail = m.read(ad + sz, gap - sz); words = struct.unpack('>%dI' % (len(tail) // 4), tail[:len(tail) // 4 * 4])
                cls = 'PAD' if all(w in (0, 0x60000000) for w in words) else 'TRUNCATED'
            cnt[cls] += 1
            allrows.append((key, '0x%x' % ad, nm, sz, gap, cls))
            if cls != 'OK': res.append((key, '0x%x' % ad, nm, sz, gap, cls))
        summ[key] = (len(rows), dict(cnt))
    for k, v in summ.items(): print(k, v)
    if a.out:
        with open(a.out, 'w') as o:
            o.write('#corpus\taddr\tname\tledger_size\tgap_to_next\tclass\n')
            for r in res: o.write('\t'.join(map(str, r)) + '\n')
    if a.all_out:
        with open(a.all_out, 'w') as o:
            o.write('#corpus\taddr\tname\tledger_size\tgap_to_next\tclass\n')
            for r in allrows: o.write('\t'.join(map(str, r)) + '\n')
    print('non-OK rows:', len(res))
if __name__ == '__main__': main()
