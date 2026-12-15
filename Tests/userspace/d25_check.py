#!/usr/bin/env python3
"""d25_check.py ae_rows.pkl  - automated expected-difference check for D25 (#283/#284, Program__assignExportSlotsByKind).
ae_rows.pkl = the 1069 trace_diff inputs of Program__assignExportSlotsByKind (Tools/userspace/emu/trace_diff.py via td_ae.py, stock vs rebuilt in the emulator), rows (verdict, detail, args, stock_status, stock_events, rebuilt_status, rebuilt_events).
The deliberate difference: the stock stores slotOwnerRegister[slot] unchecked, a slot outside 0..50 writes outside the frame table (emulator: write fault at an unmapped address);
the rebuilt skips the store. EXPECTED: every FAULT_MISMATCH row has a stock last event ('F','write',addr) and the rebuilt has NO write fault; no row of any other verdict has
a stock write fault while the rebuilt does not (control: the check would flag a difference elsewhere).  Exit 0 = pass."""
import pickle, sys, collections
rows = pickle.load(open(sys.argv[1], 'rb'))
def last(ev): return ev[-1] if ev else None
def sw(ev): e = last(ev); return e is not None and e[0] == 'F' and e[1] == 'write'
cnt = collections.Counter(); bad = []
for (v, det, ia, sa, se, ra, re_) in rows:
    stock_wf = sw(se); reb_wf = sw(re_)
    cnt[(v, 'stock_write_fault' if stock_wf else 'stock_other', 'rebuilt_write_fault' if reb_wf else 'rebuilt_other')] += 1
    if v == 'FAULT_MISMATCH' and not (stock_wf and not reb_wf): bad.append(('mismatch-not-stock-write', v, det))
    if v != 'FAULT_MISMATCH' and stock_wf and not reb_wf: bad.append(('unexpected stock-only write fault', v, det))
for k, n in sorted(cnt.items()): print(n, k)
fm = sum(n for (v, _, _), n in cnt.items() if v == 'FAULT_MISMATCH')
print('FAULT_MISMATCH rows:', fm, ' violations:', len(bad))
for b in bad[:5]: print('VIOLATION', b)
print('RESULT:', 'PASS' if not bad and fm > 0 else 'FAIL')
sys.exit(0 if not bad and fm > 0 else 1)
