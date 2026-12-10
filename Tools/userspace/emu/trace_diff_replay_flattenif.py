#!/usr/bin/env python3
"""trace_diff_replay_flattenif.py STOCK REBUILT LEDGER NM SYMMAP PRE_PREFIX NTRIALS - replay the fnfuzz graph-spec arenas (PREDUMP of trial t) through trace_diff's eval_input: the same inputs, the unicorn
trace differential (reads/writes/calls in order, two stack fills) instead of the arena digest.
Setup: for t in 0..N-1 run `FNFUZZ_PREDUMP=pre/x fnfuzz ... glp_flattenif_spec.txt LEDGER STOCK REBUILT t+1` and keep x.R.pre as pre/x.t<t>.R.pre and the trial's `args` (AT line) as pre/x.t<t>.args (Tests/userspace/flattenif/);
run as `TD_HEAP=1 python3 -I trace_diff_replay_flattenif.py ...` with unicorn on the path.  The LEDGER also needs rows for _regHashFunction (stock 0x97c0b4a4) and _regEqualsFunction (0x97c0b4ac): the hash tables the
function builds hold their addresses.  filt() drops the store of usage word 3 (uninitialised in the stock too, see the comment).  Reports, per trial, the verdict under each stack fill and whether either image's own run changes with the fill."""
import sys, os, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
os.environ.setdefault('TD_HEAP', '1')
import trace_diff as td
stock, reb, ledger, nm, symmap, prefix, n = sys.argv[1:8]; n = int(n)
td._init(stock, reb, symmap, nm, ledger, None, os.environ.get('TD_NARGS'), 0, None)
row = td.load_row(ledger, '_FlattenIf'); G = td._G
def filt(run):
    # drop the 4-byte store of usage word 3 into every 0x1c-byte usage chunk (alloc+0x18): _PPStreamAddTempUsage copies FOUR words of the caller's usage record, the stock's _AddTempRegister
    # initialises three (frame words 0x40/0x44/0x48; 0x97c0b4d0..0x97c0b50c) - the fourth is uninitialised stack in the STOCK too (residue differs between the images by construction)
    ev = run[1]; out = []; allocs = set(); i = 0
    for k, e in enumerate(ev):
        if e[0] == 'C' and e[1] == '_calloc' and repr(e[2][:2]) == '(28, 1)':
            for e2 in ev[k + 1:k + 8]:
                if e2[0] in ('WH', 'W', 'WS') and e2[1] >= 0x5c000000: allocs.add(e2[1]); break
    for e in ev:
        if e[0] in ('W', 'WS', 'WH') and (e[1] - 0x18) in allocs: continue
        out.append(e)
    return (run[0], out) + tuple(run[2:])
cnt = collections.Counter(); stat = collections.Counter(); first = {}
for t in range(n):
    arena = open('%s.t%d.R.pre' % (prefix, t), 'rb').read(); args = [int(x, 16) for x in open('%s.t%d.args' % (prefix, t)).read().split()]
    ia = (args + [0] * 8)[:8]
    v, det, aA, bA = td.eval_input(row, ia, [0] * 4, [], arena, G['sims'], G['ctl'], full=True)
    (ssA, srA), (ssB, srB) = G['sims']['A'], G['sims']['B']
    aB = ssB.run(row['stock'], ia, [0] * 4, [], arena); bB = srB.run(row['reb'], ia, [0] * 4, [], arena)
    vA, dA = td.compare(filt(aA), filt(bA), row['rc']); vB, dB = td.compare(filt(aB), filt(bB), row['rc'])       # stock vs rebuilt under the SAME stack fill (0 / 0x5a5a5a5a)
    sdiff = not td.same_run(filt(aA), filt(aB)); rdiff = not td.same_run(filt(bA), filt(bB))                      # does the image's own run change with the fill?
    key = 'fillA:%s fillB:%s stock-fill-dep:%s rebuilt-fill-dep:%s' % (vA, vB, sdiff, rdiff)
    cnt[key] += 1; stat[(aA[0], bA[0])] += 1
    if key not in first: first[key] = (t, (dA or dB or '')[:300])
print('%d trials: %s' % (n, dict(cnt))); print('end states (stock,rebuilt):', dict(stat))
for k, (t, d) in first.items(): print('first %s: trial %d %s' % (k, t, d))
