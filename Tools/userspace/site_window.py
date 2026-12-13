#!/usr/bin/env python3
"""site_window.py STOCK_DIS SITE_ADDR - print the stock instructions from the previous call (bl/bctrl/blrl) to SITE_ADDR: which argument registers are set, and where (issue #335 triage)."""
import sys, re
f, site = sys.argv[1], int(sys.argv[2], 16)
rows = [(int(m.group(1), 16), m.group(2).replace('\t', ' ')) for l in open(f, errors='replace') for m in [re.match(r'([0-9a-f]{8})\t(.*)', l.rstrip('\n'))] if m]
i = [k for k, (a, _) in enumerate(rows) if a == site][0]; j = i
while j > 0 and not re.match(r'(bl |bctrl|blrl|bla )', rows[j - 1][1]): j -= 1
for a, t in rows[j - 1:i + 1]: print('%x %s' % (a, t))
