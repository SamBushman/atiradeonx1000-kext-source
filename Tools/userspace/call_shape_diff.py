#!/usr/bin/env python3
"""call_shape_diff.py CORPUS_DIR STOCK.dis[,more] HEAD.dis FUNCS.txt OUT.tsv (fork G, Dec 19): per function, compare the stock and rebuilt CALL SHAPE:
ordered callee names, per call the constant args (li) and the frame-address args relative to the function's lowest passed frame offset, plus the multiset of
(callee,argreg,const). Reports SAME-SHAPE / ORDER (same multiset, different order) / DIFF (multiset differs: calls added/removed/args changed).
Built on frame_arg_audit's scanner; a first-pass triage aid, not a proof."""
import sys, os, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import frame_arg_audit as F
cdir, sdis, hdis, funcs, out = sys.argv[1:6]
fl = F.parse_corpus(cdir)
sd = []
for p in sdis.split(','): sd += F.read_dis(p)
sf, sr = F.build_stock(fl, sd); hf, hr = F.build_head(F.read_dis(hdis), set(fl))
names = [l.split('\t')[0].strip() for l in open(funcs) if l.strip()]
def shape(calls):
    seq = []; bag = collections.Counter()
    for (callee, o, args) in calls:
        c = F.norm(callee)
        if c.startswith('sub_') or c == '<indirect>': c = '<' + ('ind' if c == '<indirect>' else 'sub') + '>'
        consts = tuple(sorted((r, v[1]) for r, v in args.items() if v[0] == 'c'))
        nsp = sum(1 for v in args.values() if v[0] == 'sp')
        seq.append((c, consts, nsp)); bag[(c, consts, nsp)] += 1
    return seq, bag
with open(out, 'w') as f:
    f.write('function\tverdict\tstock_calls\thead_calls\tonly_stock\tonly_head\n')
    for n in names:
        s = sf.get(n); h = hf.get(n) or hf.get('_' + n)
        if s is None or h is None:
            f.write('%s\tMISSING(%s)\t\t\t\t\n' % (n, 'stock' if s is None else 'head')); continue
        ss, sb = shape(F.scan_function(s, sr, None, True)); hs, hb = shape(F.scan_function(h, hr, None, True))
        if sb == hb: v = 'SAME-SHAPE' if [x[0] for x in ss] == [x[0] for x in hs] else 'ORDER'
        else: v = 'DIFF'
        os_ = '; '.join('%s%s/sp%d' % x for x in (sb - hb)); oh = '; '.join('%s%s/sp%d' % x for x in (hb - sb))
        f.write('%s\t%s\t%d\t%d\t%s\t%s\n' % (n, v, len(ss), len(hs), os_[:300], oh[:300]))
