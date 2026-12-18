#!/usr/bin/env python3
"""ppc_incoming_arg_check.py STOCK HEAD [--all] [--map CORPUS_DIR]...   exact acceptance rule for caller-frame (incoming stack-arg area) accesses  (#351/#352).

For every function F present in both images: from the STOCK twin compute U_stock(F) = the highest caller-frame END offset it reads or writes, relative to its entry sp (caller sp):
rel = d - framesize for d(r1) before it pops its frame (addi r1,r1,framesize), rel = d after the pop / in a frameless function.  Only rel >= 24 counts (below that is the linkage area).
`addi rX,r1,d` (address of a stack slot) counts as rel+4.  Accesses through a frame-pointer alias (mr r30|r31,r1 / addi r30|r31,r1,k) are tracked as r1-relative.
The area every caller reserves is at least 56 bytes (8 words, r3..r10 homes), so  ALLOWED(F) = max(56, U_stock(F)).
For the HEAD twin compute S_head(F) = the highest END offset of any STORE (stw/sth/stb/stfs/stfd, not stmw/stwu) to the caller frame.   S_head(F) > ALLOWED(F)  =>  DEFECT (the head writes
caller memory the stock function never touches: the #351/#352 class, a sibling call or prologue that stores arg words 9+).  Within the allowed area is fine.

Twins: by symbol name; `--map DIR` (repeatable) adds stock functions from the corpus header comments  `/* NAME @ 0xADDR (N bytes) */`  (the stock images of GLDriver/glprog are mostly stripped).
A function with no stock twin ("head-only") is judged against its CALLERS: for each head function C the reservation R(C) = max(56, highest end of the stack words C stores in its own outgoing
area [24, framesize) in the instruction window before any of its calls (bl / bctrl)); ALLOWED(F) = min R(C) over the direct (bl) callers C.  A head-only function with no direct caller, a frame built
with stwux, or an unreadable frame is reported NOT-JUDGED (listed with --all).   Exit status 1 if any DEFECT.
Known limitations (honest): R(C) is the passed-argument high-water of C, a close proxy of what gcc reserved; calls through function pointers in C count (bctrl) but a callee reached ONLY
indirectly is not judged; stores through registers other than r1/r30/r31 are not seen."""
import sys, re, glob, os, capstone
here = __file__.rsplit('/', 1)[0]; src = open(here + '/macho_ppc_dis.py').read().replace('\nmain()\n', '\n'); ns = {'__name__': 'md'}; exec(compile(src, 'md', 'exec'), ns)
cs = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32 + capstone.CS_MODE_BIG_ENDIAN)
W = {'stw': 4, 'sth': 2, 'stb': 1, 'stfs': 4, 'stfd': 8, 'lwz': 4, 'lhz': 2, 'lha': 2, 'lbz': 1, 'lfs': 4, 'lfd': 8}
def corpus_map(dirs):
    m = {}
    for dd in dirs:
        for f in glob.glob(os.path.join(dd, '**', '*.c*'), recursive=True):
            for l in open(f, errors='replace'):
                g = re.match(r'/\* (\S+) @ 0x([0-9a-f]+) \((\d+) bytes\) \*/', l)
                if g: m[g.group(1)] = (int(g.group(2), 16), int(g.group(3)))
    return m
def funcs_of(path, cmap=None):
    d, segs, syms = ns['load'](path); fl = {}
    syms = [(a, n) for a, n in syms if any(sn == '__TEXT' and vm <= a < vm + vs for sn, vm, vs, fo, fs in segs)]
    for k, (a, n) in enumerate(syms): fl[n] = (a, min(syms[k+1][0] if k + 1 < len(syms) else a + 4096, a + 40000))
    if cmap:
        for n, (a, sz) in cmap.items():
            for nm in (n, '_' + n, n.lstrip('_')):
                if nm not in fl or True: fl[nm] = (a, a + sz) if nm in fl or nm == n else fl.get(nm, (a, a + sz))
    return d, segs, fl
def scan(d, segs, fl):
    out = {}; calls = {}      # calls[callee_addr] = [caller names]
    for n, (a, end) in fl.items():
        try: o = ns['off'](segs, a)
        except KeyError: continue
        ins = list(cs.disasm(d[o:o+(end-a)], a)); fs = None; popped = False; used = 24; stores = 24; first = None; alias = {}; apro = {}; bad = None; ended = False; seen_tg = False
        outg = 56; win = 24; callsites = []
        tg = set()
        for x in ins:
            if x.mnemonic.startswith('b') and x.mnemonic not in ('blr', 'bctr', 'bctrl', 'blrl', 'bl'):
                g = re.search(r'(?:^|, )(0x[0-9a-f]+)$', x.op_str)
                if g: tg.add(int(g.group(1), 16))
        for x in ins:
            mn, ops = x.mnemonic, x.op_str
            if x.address in tg: seen_tg = True; popped = False; alias = dict(apro)   # at a join only prologue-defined frame-pointer aliases survive      # a jump target is reached from the in-frame body, not from a pop sequence
            if not mn.startswith(('st', 'cmp', 'b', 'mt', 'fcmp', 'dcb', 'icb', 'sync', 'isync', 'eieio', 'nop', 'tw')) and ops and not (mn == 'addi' and re.match(r'r(30|31), r1,', ops)) and not (mn == 'mr' and re.match(r'r(30|31), r1$', ops)):
                d0 = ops.split(',')[0].strip()
                if d0 in alias: del alias[d0]       # r30/r31 overwritten: no longer a frame-pointer alias
            if mn == 'stwux' and ops.startswith('r1,'): bad = 'stwux frame'
            if mn == 'stwu' and ops.startswith('r1, -') and (fs is None or ended):
                fs = int(re.match(r'r1, -(\S+)\(r1\)', ops).group(1), 0); popped = False; ended = False; continue
            if fs and mn == 'addi' and ops == 'r1, r1, %#x' % fs: popped = True; continue
            if mn == 'mr' and re.match(r'r(30|31), r1$', ops):
                alias[ops.split(',')[0]] = 0
                if not seen_tg: apro[ops.split(',')[0]] = 0
                continue
            m = re.match(r'(r(?:30|31)), r1, (-?\S+)$', ops) if mn == 'addi' else None
            if m:
                alias[m.group(1)] = int(m.group(2), 0)
                if not seen_tg: apro[m.group(1)] = int(m.group(2), 0)
            m = re.match(r'(\w+) \S+, (-?\S+)\((r1|r30|r31)\)$', mn + ' ' + ops)
            if m and m.group(1) in W and (m.group(3) == 'r1' or (m.group(3) in alias and not popped)):
                dd = int(m.group(2), 0) + (alias.get(m.group(3), 0) if m.group(3) != 'r1' else 0)
                rel = dd if (fs is None or popped) else dd - fs
                if rel >= 24:
                    e = rel + W[m.group(1)]; used = max(used, e)
                    if m.group(1).startswith('st'):
                        if e > stores: stores = e; first = x.address
                if fs and not popped and m.group(1).startswith('st') and 24 <= dd < fs and (m.group(3) == 'r1'): win = max(win, dd + W[m.group(1)])
                continue
            m = re.match(r'r\d+, r1, (-?\S+)$', ops) if mn == 'addi' else None
            if m:
                dd = int(m.group(1), 0); rel = dd if (fs is None or popped) else dd - fs
                if rel >= 24: used = max(used, rel + 4)
            if mn in ('bl', 'bctrl', 'blrl'):
                outg = max(outg, win)
                if mn == 'bl':
                    t = int(ops, 0) if re.match(r'^(0x)?[0-9a-f]+$', ops) else None
                    if t is not None: callsites.append(t)
                win = 24
            if mn in ('b', 'blr', 'bctr'): popped = False; ended = True
        out[n] = dict(addr=a, used=used, stores=stores, first=first, outg=outg, bad=bad, calls=callsites)
    return out
args = [a for a in sys.argv[1:] if not a.startswith('--')]; allf = '--all' in sys.argv; mapdirs = []
for i, a in enumerate(sys.argv):
    if a == '--map': mapdirs.append(sys.argv[i+1]); args = [x for x in args if x != sys.argv[i+1]]
cm = corpus_map(mapdirs) if mapdirs else None
sd, ssg, sfl = funcs_of(args[0], cm); hd, hsg, hfl = funcs_of(args[1], None)
st = scan(sd, ssg, sfl); hh = scan(hd, hsg, hfl)
byaddr = {v['addr']: n for n, v in hh.items()}; callers = {}
for cn, v in hh.items():
    for t in set(v['calls']):
        if t in byaddr: callers.setdefault(byaddr[t], []).append(cn)
nd = nj = nh = nn = 0
for n in sorted(hh, key=lambda n: hh[n]['addr']):
    h = hh[n]
    if h['bad']: nn += 1; allf and print('NOT-JUDGED %s head %08x: %s' % (n, h['addr'], h['bad'])); continue
    if n in st and not st[n]['bad']: allowed = max(56, st[n]['used']); basis = 'stock twin up to %#x' % st[n]['used']; nj += 1
    elif n in callers and n not in st:
        allowed = min(hh[c]['outg'] for c in callers[n]); basis = 'min caller reservation %#x over %d callers' % (allowed, len(callers[n])); nh += 1
    else:
        nn += 1; allf and print('NOT-JUDGED %s head %08x: no stock twin and no direct caller' % (n, h['addr'])); continue
    if h['stores'] > allowed: print('DEFECT %s head %08x: stores to caller sp+%#x (first at %08x) > allowed %#x (%s)' % (n, h['addr'], h['stores'], h['first'], allowed, basis)); nd += 1
    elif allf: print('ok     %s head stores to %#x <= allowed %#x (%s)' % (n, h['stores'], allowed, basis))
print('# judged %d against a stock twin, %d against their callers; %d not judged; %d DEFECT' % (nj, nh, nn, nd))
sys.exit(1 if nd else 0)
