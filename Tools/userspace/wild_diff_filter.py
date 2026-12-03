#!/usr/bin/env python3
"""wild_diff_filter.py STOCK_DIS WILD_OUT - #311: filters the `WILDCALL` rows of gleng_ctx_diff.py (GC_WILDCTX=1) down to the registers the STOCK code really defines in the window
(since the previous call) before the indirect call through that ctx slot (`lwz r12,SLOT(rX) ... bctrl`): a register that differs but is not written in the window is a stale value
the stock left in it (the callee reads it only if it takes that many arguments - a candidate to read, not a defect).  Output: function, call #, slot, differing registers written in the window."""
import re, sys, collections
funcs = collections.OrderedDict(); cur = None
for l in open(sys.argv[1], errors='replace'):
    l = l.rstrip('\n'); m = re.match(r'^([A-Za-z_$.][^\s:]*):\s*$', l)
    if m: cur = m.group(1); funcs[cur] = []; continue
    t = l.split('\t')
    if cur and len(t) >= 2 and re.fullmatch(r'[0-9a-f]{8}', t[0]): funcs[cur].append((t[1].strip(), t[2].strip() if len(t) > 2 else ''))
DEST = re.compile(r'^(r|f)(\d+)')
def windows(fn):
    """slot -> list of sets of registers written in the window before each `bctr/bctrl` whose r12 was loaded from that slot offset"""
    out = collections.defaultdict(list); win = []; slot = None
    for op, ar in funcs.get(fn, []):
        if op in ('bl', 'bla', 'blrl', 'blr'): win = []; slot = None; continue
        if op in ('bctr', 'bctrl'):
            if slot is not None: out[slot].append(set(win))
            win = []; slot = None; continue
        mm = re.match(r'^r12,(0x[0-9a-f]+)\(r\d+\)', ar)
        if op == 'lwz' and mm: slot = int(mm.group(1), 16); continue
        if op.startswith(('st', 'cmp', 'fcmp', 'b', 'mt', 'tw')): continue
        d = DEST.match(ar.split(',')[0]) if ar else None
        if d: win.append(d.group(1) + d.group(2))
    return out
for l in open(sys.argv[2]):
    m = re.match(r'^WILDCALL (\S+)\s+#(\d+) slot (0x[0-9a-f]+) DIFF (.*)$', l.rstrip())
    if not m: continue
    fn, k, slot, det = m.group(1), int(m.group(2)), int(m.group(3), 16) - 0x70000, m.group(4)
    ws = windows(fn).get(slot, [])
    written = set().union(*ws) if ws else None
    regs = []
    for part in det.split('; '):
        r = part.split(':')[0].rstrip('*')
        if r in ('r3', 'f0'): continue
        if re.fullmatch(r'r(?:[4-9]|10)|f(?:[1-9]|1[0-3])', r) and (written is None or r in written): regs.append(part)
    if regs: print('%s\t#%s\tslot ctx+%#x\t%s%s' % (fn, k, slot - 0x4000 + 0x4000, '; '.join(regs), '' if written is not None else '  (no static window found)'))
