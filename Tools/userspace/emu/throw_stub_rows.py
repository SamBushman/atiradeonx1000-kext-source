#!/usr/bin/env python3
"""throw_stub_rows.py STOCK HEAD OUT_TSV DIR...  (fork F, Dec 18; H request): rows whose target block contains (within its first 4 insns) a `bl` to a noreturn __throw_*/ __cxa_throw callee.
Both images abort there (fault-vs-fault identical), so the row cannot close as is. Emit the same command with the throw callee's DEFINITION forced by FNFUZZ_STUBFN to return 0 (call + arguments compared, both sides continue).
Head offset = head symbol (or _raw_entry_<stock addr>) of the definition. Rows come from each DIR/g5_cmds_stubfn.tsv."""
import sys, re, collections
sys.path.insert(0, __file__.rsplit('/', 1)[0])
import solve_reach as sr
STOCK, HEAD, OUT = sys.argv[1:4]; img = sr.Image(STOCK); imps = sr.import_stubs(img)
hs = sr.load_macho(HEAD)[2]; hc = collections.Counter(hs.values()); hn = {n: a for a, n in hs.items()}
defs = {n: a for a, n in img.syms.items()}
isthrow = lambda n: '__throw_' in n or n.lstrip('_') in ('cxa_throw', 'cxa_rethrow')
out = []
for d in sys.argv[4:]:
    for l in open(d + '/g5_cmds_stubfn.tsv'):
        q = l.rstrip('\n').split('\t'); b = int(q[1], 16)
        if len(q) < 5 or 'NOT-FORCEABLE' in l: continue
        tg = None
        for x in sorted(img.insns(b, b + 16).values(), key=lambda x: x.address)[:4]:
            if x.mnemonic == 'bl':
                t = int(x.op_str, 0); n = imps.get(t) or img.syms.get(t)
                if n and isthrow(n): tg = (t, n); break
        if not tg: continue
        n = tg[1]; da = defs.get(n)
        if da is None or n.lstrip('_') in ('cxa_throw', 'cxa_rethrow'): out.append(q[:5] + ['THROW-CALLEE-NOT-DEFINED-IN-IMAGE:' + n]); continue
        hname = n if hc.get(n, 0) == 1 else ('_raw_entry_%x' % da if hc.get('_raw_entry_%x' % da, 0) == 1 else None)
        if hname is None: out.append(q[:5] + ['THROW-CALLEE-NO-HEAD-SYMBOL:' + n]); continue
        item = '%x=%x:0x0' % (da, hn[hname]); cmd = q[4]
        m = re.search(r"FNFUZZ_STUBFN=(\S+)", cmd)
        cmd = cmd.replace(m.group(0), m.group(0) + ',' + item, 1) if m else re.sub(r'(FNFUZZ_BIN=\S+ )', r'\1FNFUZZ_STUBFN=' + item + ' ', cmd, 1)
        out.append(q[:4] + [cmd, 'throw-stubbed:' + n])
open(OUT, 'w').write(''.join('\t'.join(r) + '\n' for r in out)); print(len(out), 'rows')
