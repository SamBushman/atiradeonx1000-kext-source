#!/usr/bin/env python3
"""remap_stubfn.py STOCK HEAD CMDS_IN CMDS_OUT (fork F, Dec 18): rewrite the head offset (RADDR) of every FNFUZZ_STUBFN item SADDR=RADDR[:...] in a commands TSV for another head image.
RADDR := the head symbol (or _raw_entry_<stock addr>, or <name>_<stock addr>) of the function that the STOCK symbol table names at SADDR. Items it cannot map are reported and the row is marked STUBFN-NOT-FORCEABLE. Prints how many items moved."""
import sys, re, collections
sys.path.insert(0, __file__.rsplit('/', 1)[0])
import solve_reach as sr
STOCK, HEAD, IN, OUT = sys.argv[1:5]; stock = sr.Image(STOCK); hs = sr.load_macho(HEAD)[2]; hc = collections.Counter(hs.values()); hn = {n: a for a, n in hs.items()}
tot = moved = 0; out = []
for l in open(IN):
    q = l.rstrip('\n').split('\t')
    m = re.search(r'FNFUZZ_STUBFN=(\S+)', q[4]) if len(q) > 4 else None
    if m:
        new = []; bad = None
        for it in m.group(1).split(','):
            sa, rest = it.split('=', 1); a = int(sa, 16); old = rest.split(':', 1); n = stock.syms.get(a); tot += 1
            hname = None
            if n is not None:
                for c in (n, '%s_%08x' % (n, a), '_raw_entry_%x' % a):
                    if hc.get(c, 0) == 1: hname = c; break
            if hname is None: bad = 'no head symbol for %x (%s)' % (a, n); break
            r = '%x' % hn[hname]; moved += (r != old[0]); new.append('%s=%s:%s' % (sa, r, old[1] if len(old) > 1 else '0x0'))
        if bad: q = q[:5] + ['STUBFN-NOT-FORCEABLE: ' + bad]
        else: q[4] = q[4].replace(m.group(0), 'FNFUZZ_STUBFN=' + ','.join(new), 1)
    out.append('\t'.join(q))
open(OUT, 'w').write('\n'.join(out) + '\n'); print('%d items, %d moved' % (tot, moved))
