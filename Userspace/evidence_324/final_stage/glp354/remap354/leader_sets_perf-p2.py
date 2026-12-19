#!/usr/bin/env python3
"""leader_sets.py STOCK_MACHO ROWS(name<TAB>stock addr) : basic-block leaders per function, independent of proof_cov (fork F, Dec 18).
Extent = [entry, next symbol of the image) with inline jump tables skipped: after a `bctr` the table (entries = K+1 from the preceding cmplwi bound K, 4 bytes each, relative to the table address) is data; its targets are leaders.
Leader rule 'callsplit' (== H's validated rule): entry, branch targets, the instruction after a conditional branch, the instruction after a call (bl/bctrl), jump-table targets, and the instruction after an unconditional b / blr / bctr that is a branch target elsewhere or follows code (reachable by fallthrough from a conditional only if listed). 'basic' = same without the after-call leaders.
Output: corpus TAB name TAB addr TAB n_callsplit TAB leaders TAB n_basic TAB note"""
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import solve_reach as sr
img = sr.Image(sys.argv[1]); rows = [l.rstrip('\n').split('\t') for l in open(sys.argv[2]) if l.strip()]
def word(a):
    for vm, vs, fo, fs, _ in img.segs:
        if vm <= a < vm + vs: return struct.unpack('>I', img.d[fo + a - vm: fo + a - vm + 4])[0]
for nm, a in rows:
    a = int(a, 16); lo, hi = img.func_of(a); lo = a
    ins = img.insns(lo, hi); addrs = sorted(ins)
    L_basic = {lo}; L_call = {lo}; skip = set(); note = []
    for ad in addrs:
        if ad in skip: continue
        i = ins[ad]; m = i.mnemonic
        if m in ('bctr',):
            k = None
            for b in range(1, 14):
                p = ins.get(ad - 4 * b)
                if p is not None and p.mnemonic.startswith('cmpl') and p.op_str.count(',') >= 2:
                    try: k = int(p.op_str.split(',')[-1].strip(), 0); break
                    except Exception: pass
            tb = ad + 4
            if k is None:   # no cmplwi bound found: table entries = consecutive words with primary opcode 0 (never valid code) right after the bctr
                n_ = 0
                while (word(tb + 4 * n_) or 0xffffffff) >> 26 == 0 and tb + 4 * n_ < hi: n_ += 1
                k = n_ - 1 if n_ else None
            if k is not None:
                for e in range(k + 1):
                    w = word(tb + 4 * e); t = (tb + w) & 0xffffffff
                    skip.add(tb + 4 * e)
                    if lo <= t < hi: L_basic.add(t); L_call.add(t)
                note.append('jt@%x(%d)' % (tb, k + 1))
            continue
        if m.startswith('b') and m not in ('blr', 'bctr', 'bctrl', 'bl', 'bla', 'blrl', 'bdnzl'):
            try:
                t = int(i.op_str.split(',')[-1].strip(), 0)
                if lo <= t < hi: L_basic.add(t); L_call.add(t)
            except Exception: pass
            if m not in ('b', 'ba'): L_basic.add(ad + 4); L_call.add(ad + 4)
        if m in ('bl', 'bla', 'bctrl', 'blrl'):   # bdnzl .+4 is the PIC get-pc idiom, not a call
            L_call.add(ad + 4)
    ok = lambda S_: sorted(x for x in S_ if x in ins and x not in skip)
    lc, lb = ok(L_call), ok(L_basic)
    print('glprog\t%s\t%x\t%d\t%s\t%d\t%s' % (nm, a, len(lc), ','.join('%x' % x for x in lc), len(lb), ';'.join(note)))
