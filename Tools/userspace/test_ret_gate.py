import sys, os
sys.path.insert(0, os.path.dirname(__file__))
from ret_gate import refuse
G = {'old_run'}
cases = [
 # need, rt, run, on_dash, expected_refuse, label
 ('i', '-', 'new_run', False, True, "NEW run typed '-' where stock defines r3 (iu/i): refused (was accepted by the dash list)"),
 ('iu', 'v', 'new_run', False, True, 'NEW run typed v, need iu: refused'),
 ('d', 'v', 'new_run', False, True, 'NEW run typed v, need d: refused'),
 (None, 'v', 'new_run', False, True, 'NEW run typed v, row absent from exact2: refused'),
 ('-', 'v', 'new_run', False, False, 'NEW run typed v, need -: accepted'),
 ('-', '-', 'new_run', False, False, "NEW run typed '-', need -: accepted"),
 ('i', 'i', 'new_run', False, False, 'NEW run typed i, need i: accepted'),
 ('d', 'i', 'new_run', False, True, 'typed i where stock returns a double: refused'),
 ('i', '-', 'old_run', False, False, "GRANDFATHERED run typed '-' need i not on dash list: stays accepted"),
 ('i', 'v', 'old_run', False, True, 'GRANDFATHERED run typed v need i: refused (old rule)'),
 ('i', '-', 'old_run', True, True, "GRANDFATHERED '-' on dash list: refused (old rule)"),
]
bad = 0
for need, rt, run, dash, exp, lab in cases:
    got = refuse(need, rt, run, G, dash)
    print(('ok  ' if got == exp else 'FAIL'), lab, '->', 'refused' if got else 'accepted')
    bad += got != exp
print('PASS' if not bad else 'FAIL %d' % bad)
sys.exit(1 if bad else 0)
