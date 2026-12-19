#!/usr/bin/env python3
"""Functions whose corpus C addresses the frame through STACKARG(0xffff....) (negative offset from caller SP = own frame,
hard-coded to STOCK's frame layout). Compare stock vs head frame size (first stwu r1,-N / stwux) -- a different size means
the hard-coded offset hits a different slot. usage: stackarg_neg_audit.py CORPUS STOCK.dis[,..] HEAD.dis OUT.tsv"""
import sys, os, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import frame_arg_audit as fa
def fsize(insns):
    for i in insns[:40]:
        if i[2] == 'stwu' and i[3].replace(' ','').startswith('r1,-'):
            m = re.match(r'r1,(-?(?:0x)?[0-9a-f]+)\(r1\)', i[3].replace(' ',''))
            if m: return int(m.group(1), 0) if m.group(1).startswith(('0x','-0x')) else int(m.group(1))
        if i[2] == 'stwux': return 'dyn'
    return None
def main():
    cdir, sdis, hdis, outp = sys.argv[1:5]
    fl = fa.parse_corpus(cdir)
    # corpus function -> count of STACKARG(0xffff) uses
    pat = re.compile(r'^/\* (\S+) @ 0x')
    uses = {}; cur = None
    for f in sorted(os.listdir(cdir)):
        if not (f.startswith('part_') and f.endswith('.c')): continue
        for ln in open(os.path.join(cdir, f), errors='replace'):
            m = pat.match(ln)
            if m: cur = m.group(1)
            elif cur and re.search(r'STACKARG\(0xffff[0-9a-f]{4}\)', ln):
                uses[cur] = uses.get(cur, 0) + len(re.findall(r'STACKARG\(0xffff[0-9a-f]{4}\)', ln))
    sd = []
    for p in sdis.split(','): sd += fa.read_dis(p)
    s_funcs, _ = fa.build_stock(fl, sd)
    h_funcs, _ = fa.build_head(fa.read_dis(hdis))
    rows = []
    for n, k in sorted(uses.items()):
        sf = s_funcs.get(n); hf = h_funcs.get(n) or h_funcs.get('_'+n) or h_funcs.get(n.lstrip('_'))
        rows.append((n, k, fsize(sf) if sf else 'nostock', fsize(hf) if hf else 'nohead'))
    with open(outp, 'w') as f:
        for r in rows: f.write('\t'.join(map(str, r)) + '\n')
    d = [r for r in rows if r[2] != r[3]]
    print(os.path.basename(os.path.dirname(cdir.rstrip('/'))), 'funcs', len(rows), 'uses', sum(uses.values()), 'frame-size-differs', len(d))
main()
