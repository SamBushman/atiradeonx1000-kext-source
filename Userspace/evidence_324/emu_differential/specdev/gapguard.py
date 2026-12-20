#!/usr/bin/env python3
"""gapguard.py STOCK.dis OUT.txt > report.tsv : for each COVERAGE-GAP row of an emurun --full output, every unreached stock block leader with the branch that guards it
(taken/fallthrough side, the branch + its compare, whether the guarding block is itself unreached = a deeper root guard)."""
import sys, re, collections
ins = {}
for l in open(sys.argv[1], errors='replace'):
    t = l.rstrip('\n').split('\t')
    if len(t) >= 2 and re.fullmatch(r'[0-9a-f]{8}', t[0]): ins[int(t[0], 16)] = (t[1].rstrip('+-'), t[2].strip() if len(t) > 2 else '')
CB = {'beq', 'bne', 'blt', 'bge', 'bgt', 'ble', 'bnl', 'bng', 'bdnz', 'bdz', 'bso', 'bns', 'bc'}
def tgt(op):
    try: return int(op.split(',')[-1].strip(), 16)
    except ValueError: return None
def preds(L):
    out = []
    p = L - 4
    if p in ins and ins[p][0] not in ('b', 'blr', 'bctr') and not ins[p][0].startswith('bclr'): out.append((p, 'fall'))
    for a, (mn, op) in ins.items():
        if (mn == 'b' or mn in CB) and tgt(op) == L: out.append((a, 'taken'))
    return out
def cmp_for(a):
    for k in range(1, 10):
        q = a - 4 * k
        if q not in ins: break
        mn, op = ins[q]
        if mn.startswith(('cmp', 'fcmp', 'cror', 'crand', 'crnor', 'andi.', 'and.', 'or.', 'rlwinm.', 'addic.', 'subf.', 'add.', 'extsb.', 'cntlzw.')) or mn.endswith('.'): return '%x: %s %s' % (q, mn, op)
        if mn in ('bl', 'bctrl', 'blr') or mn == 'b' or mn in CB: break
    return '?'
def block_start(a):
    while (a - 4) in ins and ins[a - 4][0] not in ('b', 'blr', 'bctr') and ins[a - 4][0] not in CB and not ins[a - 4][0].startswith('bclr'): a -= 4
    return a
print('row\tunreached_leader\tguard_branch\tside\tcompare\tguard_block_unreached')
for l in open(sys.argv[2]):
    if not l.startswith('ROW') or 'COVERAGE-GAP' not in l: continue
    m = re.match(r'ROW (\S+) .*? uncov (\S*)', l.strip())
    if not m: continue
    row = m.group(1); unc = [int(x, 16) for x in m.group(2).split(',') if x]
    # leaders are offsets relative to the image base: dis addresses are image addresses; the .dis uses file vmaddr (same base as ledger stock_addr)
    uset = set(unc)
    for L in unc:
        ps = preds(L)
        if not ps: print('%s\t%x\tno-predecessor-found\t-\t-\t-' % (row, L)); continue
        for a, side in ps:
            mn, op = ins[a]
            if mn in CB:
                print('%s\t%x\t%x: %s %s\t%s\t%s\t%s' % (row, L, a, mn, op, side, cmp_for(a), 'yes' if block_start(a) in uset else 'no'))
            else:
                print('%s\t%x\t%x: %s %s\t%s\t-\t%s' % (row, L, a, mn, op, side, 'yes' if block_start(a) in uset else 'no'))
