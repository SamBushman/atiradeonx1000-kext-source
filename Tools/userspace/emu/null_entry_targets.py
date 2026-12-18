#!/usr/bin/env python3
"""null_entry_targets.py STOCK_MACHO LEDGER_DIR OUTDIR [--window N] (fork F, Dec 18; coordinator request, issue #353 -fno-delete-null-pointer-checks).
NULL entry-test class: functions whose STOCK entry tests r3 (arg0) against zero (cmpwi/cmplwi r3,0 or `mr rX,r3` then a compare of rX with 0, within the first N instructions, followed by a conditional branch).
For each, a directed spec: arg 0 = NULL (every other declared argument also NULL: bounded, one case per function, no solving). Rows are emitted for the ledger the function lives in (rz, else ctx, else imp).
Output: OUTDIR/null_<func>_<addr>.spec, OUTDIR/null_entry_cmds.tsv (same columns as g5_cmds.tsv: func, entry, ledger, func, command, note), OUTDIR/null_entry_list.tsv (function, entry, test insn address, test text, arity).
Whether the head differs on these cases is decided by a real G5 run only; nothing here claims a difference."""
import sys, os, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import solve_reach as sr
STOCK, LD, OUT = sys.argv[1:4]; W = int(sys.argv[sys.argv.index('--window') + 1]) if '--window' in sys.argv else 14
os.makedirs(OUT, exist_ok=True); img = sr.Image(STOCK)
funcs = {}                                                            # entry -> (name, ledger, arity)
for t in ('imp', 'ctx', 'rz'):                                        # rz last: the preferred ledger wins
    f = os.path.join(LD, '%s_real.tsv' % t)
    if not os.path.exists(f): continue
    for l in open(f):
        q = l.rstrip('\n').split('\t')
        if l.startswith('#') or len(q) < 6: continue
        funcs[int(q[2], 16)] = (q[1], t, 0 if q[5] == '-' else len(q[5]))
rows = []; lst = []
for entry, (name, led, ar) in sorted(funcs.items()):
    fe = img.func_of(entry)
    if not fe or fe[0] != entry or ar < 1: continue
    ins = sorted(img.insns(entry, min(fe[1], entry + 4 * W)).values(), key=lambda i: i.address); alias = {'r3'}; hit = None
    for k, i in enumerate(ins):
        o = [x.strip() for x in i.op_str.split(',')]
        if i.mnemonic == 'mr' and len(o) == 2 and o[1] in alias: alias.add(o[0])
        if i.mnemonic in ('cmpwi', 'cmplwi') and o[-2] in alias and o[-1] in ('0', '0x0'):
            nxt = ins[k + 1:k + 4]
            if any(j.mnemonic.startswith(('beq', 'bne', 'bgt', 'blt', 'ble', 'bge')) for j in nxt): hit = (i.address, '%s %s' % (i.mnemonic, i.op_str)); break
        if i.mnemonic in ('bl', 'blr', 'bctr', 'bctrl'): break
    if not hit: continue
    sp = '%s/null_%s_%x.spec' % (OUT, name, entry)
    with open(sp, 'w') as f:
        f.write('# %s: NULL entry-test case (stock tests %s at 0x%x): arg0 = NULL%s; directed, not solved\nfunc %s\n' % (name, hit[1], hit[0], ', all other declared args NULL' if ar > 1 else '', name))
        for a in range(ar): f.write('  arg %d pick 0\n' % a)
    cmd = 'FNFUZZ_BIN=~/rung3/g181_g1/fnfuzz_stubfn_cov8 sh ~/rung3/fnf_F/solver_run.sh %s %s %s - 20' % (name, led, os.path.basename(sp))
    rows.append([name, '%x' % entry, led, name, cmd, 'null-entry']); lst.append([name, '%x' % entry, '%x' % hit[0], hit[1], str(ar)])
open(OUT + '/null_entry_cmds.tsv', 'w').write(''.join('\t'.join(r) + '\n' for r in rows))
open(OUT + '/null_entry_list.tsv', 'w').write(''.join('\t'.join(r) + '\n' for r in lst))
print('%d of %d ledger functions test arg0 against 0 in the first %d insns' % (len(rows), len(funcs), W))
