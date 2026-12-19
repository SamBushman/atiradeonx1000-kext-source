#!/usr/bin/env python3
"""Dynamic stack allocation audit: per function count of `stwux r1,...` (alloca / VLA SP move) in stock vs head.
usage: alloca_audit.py CORPUS_DIR STOCK.dis[,more] HEAD.dis OUT.tsv
Flags: stock_stwux > head_stwux (real alloca emulated/dropped). Also lists head stwux > stock (informational)."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import frame_arg_audit as fa
def cnt(insns):
    return sum(1 for i in insns if i[2] == 'stwux' and i[3].replace(' ', '').split(',')[1:2] == ['r1'])
def main():
    cdir, sdis, hdis, outp = sys.argv[1:5]
    fl = fa.parse_corpus(cdir)
    sd = []
    for p in sdis.split(','):
        sd += fa.read_dis(p)
    s_funcs, _ = fa.build_stock(fl, sd)
    h_funcs, _ = fa.build_head(fa.read_dis(hdis))
    rows = []; n = both = 0
    for name in sorted(s_funcs):
        hf = h_funcs.get(name) or h_funcs.get('_' + name) or h_funcs.get(name.lstrip('_'))
        if hf is None: continue
        both += 1
        s, h = cnt(s_funcs[name]), cnt(hf)
        if s or h:
            rows.append((name, s, h, 'MISSING' if s > h else ('EXTRA' if h > s else 'same')))
    with open(outp, 'w') as f:
        for r in rows: f.write('\t'.join(map(str, r)) + '\n')
    print(os.path.basename(cdir.rstrip('/')), 'funcs-in-both', both, 'with-stwux', len(rows),
          'MISSING', sum(1 for r in rows if r[3] == 'MISSING'), 'EXTRA', sum(1 for r in rows if r[3] == 'EXTRA'))
main()
