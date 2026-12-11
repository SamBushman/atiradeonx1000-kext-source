#!/usr/bin/env python3
"""function_diff_show.py OLD_DIS NEW_DIS FUNC... - difflib of one function's instructions with registers abstracted to R (big constants/symbols masked), listing inserted/deleted/replaced instructions with the real operands."""
import sys, os, re, difflib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from width_audit import load_ours
from image_function_diff import norm_ops
old = load_ours(sys.argv[1]); new = load_ours(sys.argv[2])
R = re.compile(r'\br\d+\b')
for n in sys.argv[3:]:
    k = n if n in old else '_' + n
    a = old[k]; b = new[k]
    ka = [(m, R.sub('R', norm_ops(o))) for _, m, o in a]; kb = [(m, R.sub('R', norm_ops(o))) for _, m, o in b]
    print('== %s  old %d new %d' % (k, len(a), len(b)))
    sm = difflib.SequenceMatcher(None, ka, kb, autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal': continue
        for x in a[i1:i2]: print('  - %s %s' % (x[1], x[2]))
        for x in b[j1:j2]: print('  + %s %s' % (x[1], x[2]))
        print('  ..')
