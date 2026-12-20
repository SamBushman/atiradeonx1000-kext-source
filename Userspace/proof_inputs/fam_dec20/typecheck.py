#!/usr/bin/env python3
"""typecheck.py SPEC...: gate - every ptr/fnqp/padd/arg-ptr type reference must be defined by a `type` line (H's pre-run check)."""
import re,sys
bad=0
for f in sys.argv[1:]:
    s=open(f).read(); defs=set(re.findall(r'(?m)^type (\w+)',s))
    refs=set(re.findall(r'(?m)^\s+(?:ptr|fnqp|fnrec\w*|padd)\s+\S+\s+(?:\d+\s+)?(\w+)',s))|set(re.findall(r'(?m)^\s+arg \d+ ptr (\w+)',s))
    refs={r for r in refs if re.match(r'[A-Za-z_]\w*$',r) and not re.match(r'(0x[0-9a-f]+|\d+)$',r)}
    miss=sorted(r for r in refs if r not in defs and r[0].isupper())
    longn=[d for d in defs if len(d)>31]
    if longn: print(f,'NAME>31 chars',longn[:3]); bad+=1
    if miss: print(f,'UNDEFINED',miss[:6]); bad+=1
sys.exit(1 if bad else 0)
