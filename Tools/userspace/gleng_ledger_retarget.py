#!/usr/bin/env python3
"""gleng_ledger_retarget.py LEDGER.tsv REBUILT.nm > OUT.tsv - rewrite the rebuilt-address column (column 4) of an fnfuzz/ctxfuzz ledger for another rebuilt image.
A ledger row is `id<TAB>C name<TAB>stock addr<TAB>rebuilt addr<TAB>size<TAB>params<TAB>ret[<TAB>...]`; the rebuilt address is the function's address in the image the ledger was
made for (nm), so a ledger is valid for ONE image only (a row pointing at the wrong function makes the harness compare unrelated code). Retargeting looks every name up in the nm of the new
image (the `#anchor` row too: its rebuilt column is the address of the anchor function, the harness derives the image's load bias from it). A name missing from the nm is reported on stderr
and its row dropped."""
import sys
led, nmf = sys.argv[1:3]
# optional 3rd argument: the corpus ledger (Userspace/<X>/ppc/ledger.tsv: `stockaddr<TAB>size<TAB>name<TAB>part<TAB>status`). A row whose name is not in the nm (the function was renamed since the
# ledger was made, e.g. FUN_xxxx -> a real name) is resolved through its STOCK address (column 3) to the corpus's current name instead of being dropped.
by_addr = {}
if len(sys.argv) > 3:
    for l in open(sys.argv[3]):
        q = l.rstrip('\n').split('\t')
        if len(q) >= 3 and q[0].startswith('0x'): by_addr[int(q[0], 16)] = q[2]
nm = {}
for l in open(nmf):
    p = l.split()
    if len(p) == 3 and p[1] in 'tT': nm.setdefault(p[2], p[0].lstrip('0') or '0')
# ledger return-type corrections applied on every retarget (fork G, Dec 18): functions whose stock AND rebuilt bodies are void but the base ledger lists `i`
# (r3 is register residue: stock leaves the caller's r3, the rebuilt body ends with a copied register). _glePreInitTOC: single caller, r3 unused, digest identical, 100 trials PASS with ret v.
RET_FIX = {'_glePreInitTOC': 'v'}
miss = 0
for l in open(led):
    p = l.rstrip('\n').split('\t')
    if l.startswith('#anchor'):
        n = p[1]
    elif len(p) >= 4 and not l.startswith('#'):
        n = p[1]
    else:
        print(l, end=''); continue
    if n not in nm and len(p) >= 3 and by_addr:
        try: n2 = by_addr.get(int(p[2], 16))
        except ValueError: n2 = None
        if n2 in nm: sys.stderr.write('retarget: %s -> %s (via stock address %s)\n' % (n, n2, p[2])); p[1] = n2; n = n2
    if n not in nm: sys.stderr.write('retarget: %s not in nm, row dropped\n' % n); miss += 1; continue
    p[3] = nm[n]
    if n in RET_FIX and len(p) >= 7 and not l.startswith('#'): p[6] = RET_FIX[n]
    print('\t'.join(p))
sys.stderr.write('retargeted %s (%d dropped)\n' % (led, miss))
