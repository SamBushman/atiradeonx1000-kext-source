import re, sys, bisect, collections
corp, ledger, sdis, rdis, rnm = sys.argv[1:6]
def load(p):
    d = []
    for l in open(p, errors='replace'):
        m = re.match(r'^([0-9a-f]{8})\t(\S+)\t?(.*)', l)
        if m: d.append((int(m.group(1), 16), m.group(2), m.group(3)))
    return d
S = load(sdis); R = load(rdis); sa = [a for a, _, _ in S]; ra = [a for a, _, _ in R]
led = sorted((int(l.split('\t')[0], 16), int(l.split('\t')[1]), l.split('\t')[2]) for l in open(ledger) if l.startswith('0x'))
nm = sorted((int(l.split()[0], 16), l.split()[2]) for l in open(rnm) if len(l.split()) == 3 and l.split()[1] in 'tT')
na = [a for a, _ in nm]; byname = {}
for i, (a, n) in enumerate(nm): byname.setdefault(n, (a, nm[i + 1][0] if i + 1 < len(nm) else a + 4))
def hist(D, A, lo, hi):
    c = collections.Counter()
    for a, m, o in D[bisect.bisect_left(A, lo):bisect.bisect_left(A, hi)]:
        if m.startswith('fctiw'): c[m] += 1
    return c
bad = 0
for i, (a, sz, n) in enumerate(led):
    e = byname.get(n) or byname.get('_' + n)
    if not e: continue
    nxt = led[i + 1][0] if i + 1 < len(led) else a + sz
    s_led, s_true, r = hist(S, sa, a, a + sz), hist(S, sa, a, max(nxt, a + sz)), hist(R, ra, e[0], e[1])
    if s_led != r or s_true != r:
        tag = 'EQUAL_TRUE' if s_true == r else 'DIFF'
        if tag == 'DIFF': bad += 1
        print(corp, n, tag, 'stock-ledger', dict(s_led), 'stock-true', dict(s_true), 'rebuilt', dict(r), 'gap', nxt - a, 'ledsz', sz)
print(corp, 'true-extent DIFF rows', bad)
