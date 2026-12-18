#!/usr/bin/env python3
"""ppc_incoming_arg_check.py STOCK HEAD [--all]   exact acceptance rule for caller-frame (incoming stack-arg area) accesses  (#351/#352).
For every function F present in both images (matched by symbol name): from the STOCK twin compute U_stock(F) = the highest caller-frame offset it reads or writes, as an end offset relative
to its entry sp (caller sp): rel = d - framesize for d(r1) before it pops its frame (addi r1,r1,framesize), rel = d after the pop / in a frameless function; only rel >= 24 counts (below that is the
linkage area: CR 4, LR 8); `addi rX,r1,d` (address of a stack slot) counts as rel+4.  The area every caller reserves is at least 56 bytes (8 words, r3..r10 homes), so
        ALLOWED(F) = max(56, U_stock(F)).
For the HEAD twin compute S_head(F) = the highest END offset (rel+width) of any STORE to the caller frame (stw/sth/stb/stfs/stfd/stwx-free displacements only; stmw/stwu excluded).
A head function with S_head(F) > ALLOWED(F) is a DEFECT: it writes caller memory the stock function never touches (the #351/#352 class: a sibling call or a prologue that stores arg words 9+).
Within the allowed area is fine.  Output: DEFECT lines (and every function with --all), then a summary.  Caveats: base registers other than r1 (frame pointers r30/r31) are not tracked;
a function with no stock twin is reported as NO-STOCK-TWIN (not judged)."""
import sys, re, importlib.util, capstone
here = __file__.rsplit('/', 1)[0]; src = open(here + '/macho_ppc_dis.py').read().replace('\nmain()\n', '\n'); ns = {'__name__': 'md'}; exec(compile(src, 'md', 'exec'), ns)
cs = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32 + capstone.CS_MODE_BIG_ENDIAN)
W = {'stw': 4, 'sth': 2, 'stb': 1, 'stfs': 4, 'stfd': 8, 'lwz': 4, 'lhz': 2, 'lha': 2, 'lbz': 1, 'lfs': 4, 'lfd': 8}
def scan(path):
    d, segs, syms = ns['load'](path); addrs = [a for a, n in syms]; out = {}
    for k, (a, n) in enumerate(syms):
        end = min(addrs[k+1] if k + 1 < len(addrs) else a + 4096, a + 40000)
        try: o = ns['off'](segs, a)
        except KeyError: continue
        fs = None; popped = False; used = 24; stores = 24; first = None
        for x in cs.disasm(d[o:o+(end-a)], a):
            mn, ops = x.mnemonic, x.op_str
            if mn == 'stwu' and ops.startswith('r1, -') and fs is None:
                fs = int(re.match(r'r1, -(\S+)\(r1\)', ops).group(1), 0); continue
            if fs and mn == 'addi' and ops == 'r1, r1, %#x' % fs: popped = True; continue
            if mn in ('b', 'blr', 'bctr'): popped = False      # end of a path: the next instruction belongs to another path, which is in the frame again (flow approximation)
            m = re.match(r'(\w+) \S+, (-?\S+)\(r1\)$', mn + ' ' + ops)
            if m and m.group(1) in W:
                dd = int(m.group(2), 0); rel = dd if (fs is None or popped) else dd - fs
                if rel >= 24:
                    e = rel + W[m.group(1)]; used = max(used, e)
                    if m.group(1).startswith('st'):
                        if e > stores: stores = e; first = x.address
                continue
            m = re.match(r'r\d+, r1, (-?\S+)$', ops) if mn == 'addi' else None
            if m:
                dd = int(m.group(1), 0); rel = dd if (fs is None or popped) else dd - fs
                if rel >= 24: used = max(used, rel + 4)
        out[n] = (a, used, stores, first)
    return out
st = scan(sys.argv[1]); hd = scan(sys.argv[2]); allf = '--all' in sys.argv; nd = nj = nt = 0
for n in sorted(hd, key=lambda n: hd[n][0]):
    a, used, stores, first = hd[n]
    if n not in st: nt += 1; continue
    nj += 1; allowed = max(56, st[n][1])
    if stores > allowed: nd += 1; print('DEFECT %s head %08x: stores to caller sp+%#x (first at %08x) > allowed %#x (stock reads/writes up to %#x)' % (n, a, stores, first, allowed, st[n][1]))
    elif allf: print('ok     %s head stores to %#x <= allowed %#x' % (n, stores, allowed))
print('# judged %d functions with a stock twin (%d head-only, not judged); %d DEFECT' % (nj, nt, nd))
sys.exit(1 if nd else 0)
