import sys, struct, os
sys.path.insert(0,'/home/sam/g5logs/proof_ledger/wt/Tools/userspace')
import proof_cov, emurun as e
# usage: mkleaders.py ledger.tsv image out.tsv colidx(2=stock,3=head)
led, img, out, col = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4])
I = e.Img(img, 0)
import bisect
SA = sorted(set(a for n_, t_, a in I.syms if a))
def gap(a):
    i = bisect.bisect_right(SA, a)
    return (SA[i] - a) if i < len(SA) else 0
with open(out, 'a') as o:
    for l in open(led):
        p = l.rstrip('\n').split('\t')
        if l.startswith('#') or len(p) < 6: continue
        name, a, size = p[1], int(p[col], 16), int(p[4])
        if size == 0 or col == 3 and os.environ.get('GAPSIZE'): size = gap(a) & ~3
        words = list(struct.unpack('>%dI' % (size // 4), I.mem[a:a + size]))
        L = proof_cov.cfg(words, a)
        L = L[0] if isinstance(L, tuple) else L
        ls = sorted(L)
        o.write('gld\t%s\t%x\t%d\t%s\t%d\t\n' % (name, a, len(ls), ','.join('%x' % x for x in ls), len(ls)))
