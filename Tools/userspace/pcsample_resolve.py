#!/usr/bin/env python3
"""pcsample_resolve.py - aggregate pcsample.dylib outputs (issue #315) per function and compare a stock set with a rebuilt set.
usage: pcsample_resolve.py --stock FILE... --reb FILE... [--top N]
Stock functions come from the corpus comments `NAME @ 0xADDR (N bytes)` in Userspace/{ATIRadeonX1000GLDriver,GLEngine}/ppc/part_*.c (vm address = pc - slide);
rebuilt functions from `nm` dumps next to the sample files (gld_reb.nm, gleng_reb.nm, same base). Images: GLDriver = ATIRadeonX1000GLDriver, GLEngine = GLEngine.bundle/GLEngine.
Rows: function, mean stock samples, mean rebuilt samples, delta, image. Everything else (libSystem, GL framework) is summed per image name."""
import re, sys, glob, bisect, collections, os
REPO = os.path.expanduser('~/atiradeonx1000-kext-source/Userspace')
def corpus(d):
    fs = []
    for p in glob.glob('%s/%s/ppc/part_*.c' % (REPO, d)):
        for l in open(p, errors='replace'):
            m = re.match(r'/\* (\S+) @ 0x([0-9a-f]+) \((\d+) bytes\) \*/', l)
            if m: fs.append((int(m.group(2), 16), int(m.group(3)), m.group(1)))
    fs.sort(); return fs
def nm(path):
    fs = []
    for l in open(path):
        t = l.split()
        if len(t) == 3 and t[1] in 'tTsS' and re.fullmatch(r'[0-9a-f]+', t[0]): fs.append((int(t[0], 16), 0, t[2]))
    fs.sort(); return fs
def lookup(fs, a, sized):
    i = bisect.bisect_right([f[0] for f in fs], a) - 1 if not hasattr(fs, 'keys') else 0
    return i
class Tab:
    def __init__(s, fs, sized): s.fs = fs; s.k = [f[0] for f in fs]; s.sized = sized
    def find(s, a):
        i = bisect.bisect_right(s.k, a) - 1
        if i < 0: return None
        st, sz, n = s.fs[i]
        if s.sized and a >= st + sz: return None
        return n
def load(path):
    pcs = []; imgs = []
    for l in open(path):
        if l.startswith('PC '): pcs.append(int(l.split()[1], 16))
        elif l.startswith('IMG '):
            t = l.split(None, 3); imgs.append((int(t[1], 16), int(t[2], 16), t[3].strip()))
    return pcs, imgs
def agg(files, tabs):
    tot = collections.Counter()
    for f in files:
        pcs, imgs = load(f)
        # image ranges: header..next header (sorted)
        hs = sorted(imgs)
        for pc in pcs:
            j = bisect.bisect_right([h[0] for h in hs], pc) - 1
            if j < 0: tot[('?', '?')] += 1; continue
            h, slide, name = hs[j]
            short = os.path.basename(name)
            if short in ('ATIRadeonX1000GLDriver', 'GLEngine') and short in tabs:
                fn = tabs[short].find(pc - slide) or ('0x%x' % (pc - slide))
                tot[(short, fn)] += 1
            else: tot[(short, '*')] += 1
    n = len(files)
    return {k: v / n for k, v in tot.items()}, sum(tot.values()) / n
def main():
    a = sys.argv[1:]; top = 25
    if '--top' in a: i = a.index('--top'); top = int(a[i + 1]); del a[i:i + 2]
    i = a.index('--stock'); j = a.index('--reb'); S = a[i + 1:j]; R = a[j + 1:]
    d = os.path.dirname(os.path.abspath(S[0]))
    st = {'ATIRadeonX1000GLDriver': Tab(corpus('ATIRadeonX1000GLDriver'), True), 'GLEngine': Tab(corpus('GLEngine'), True)}
    rb = {'ATIRadeonX1000GLDriver': Tab(nm(d + '/gld_reb.nm'), False), 'GLEngine': Tab(nm(d + '/gleng_reb.nm'), False)}
    sa, stot = agg(S, st); ra, rtot = agg(R, rb)
    print('mean samples per run: stock %.0f rebuilt %.0f' % (stot, rtot))
    # per image totals
    for img in ('ATIRadeonX1000GLDriver', 'GLEngine'):
        s = sum(v for k, v in sa.items() if k[0] == img); r = sum(v for k, v in ra.items() if k[0] == img)
        print('%-24s stock %7.0f rebuilt %7.0f delta %+7.0f' % (img, s, r, r - s))
    for img in sorted(set(k[0] for k in list(sa) + list(ra)) - {'ATIRadeonX1000GLDriver', 'GLEngine'}):
        s = sa.get((img, '*'), 0); r = ra.get((img, '*'), 0)
        if max(s, r) > 100: print('%-24s stock %7.0f rebuilt %7.0f delta %+7.0f' % (img, s, r, r - s))
    rows = []
    for k in set(sa) | set(ra):
        if k[1] == '*': continue
        rows.append((ra.get(k, 0) - sa.get(k, 0), k, sa.get(k, 0), ra.get(k, 0)))
    rows.sort(key=lambda x: -abs(x[0]))
    for d_, k, s, r in rows[:top]: print('%-34s %-8s stock %7.1f rebuilt %7.1f delta %+7.1f' % (k[1], k[0][:8], s, r, d_))
main()
