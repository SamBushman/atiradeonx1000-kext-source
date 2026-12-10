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
byname = {}
for i, (a, n) in enumerate(nm): byname.setdefault(n, (a, nm[i + 1][0] if i + 1 < len(nm) else a + 4))
def cnt(D, A, lo, hi):
    i0 = bisect.bisect_left(A, lo); i1 = bisect.bisect_left(A, hi); plain = diamond = 0
    for i in range(i0, i1):
        if D[i][1].startswith('fctiw'):
            w = [D[j][1] for j in range(max(i0, i - 5), i)]
            if 'cror' in w and any(x.startswith('fsub') for x in w[-3:]) or (i + 0 > 0 and D[i-1][1] == 'beq' and 'cror' in w): diamond += 1
            else: plain += 1
    return plain, diamond
for i, (a, sz, n) in enumerate(led):
    e = byname.get(n) or byname.get('_' + n)
    if not e: continue
    s = cnt(S, sa, a, a + sz); r = cnt(R, ra, e[0], e[1])
    if s != r: print(corp, n, 'stock(plain,diamond)', s, 'rebuilt', r)
