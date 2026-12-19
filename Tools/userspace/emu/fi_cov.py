#!/usr/bin/env python3
"""fi_cov.py DIR LEADERS_TSV : run every row of DIR/emu_cmds.tsv through fi_emu (stock GLDriver), print per-spec hit leader counts and the union vs the leader list (column 5 of the leader_sets output)."""
import sys, subprocess, os, re
D, L = sys.argv[1], sys.argv[2]
leaders = set(int(x, 16) for x in open(L).read().split('\n')[0].split('\t')[4].split(','))
env = dict(os.environ, SC_COVER='1', SC_FULL='1', SC_MAXINS=os.environ.get('SC_MAXINS', '3000000'))
G = '/home/sam/Documents/ATI-X1900-Decomp/tiger-hd-pull/ATIRadeonX1000GLDriver.bundle.bin'
union = set(); hits = {}
rows = [l for l in open(D + '/emu_cmds.tsv') if l.strip()]
for l in rows:
    one = D + '/_one.tsv'; open(one, 'w').write(l)
    p = subprocess.run([sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'fi_emu.py'), D, one, G], capture_output=True, text=True, env=env)
    out = p.stdout + p.stderr
    m = re.search(r'^COVER (\S+) returned=(\S+) why=(\S+) ?(.*)$', out, re.M)
    if not m: print('NO COVER', l[:60], out[-300:]); continue
    seen = set(int(x, 16) for x in m.group(4).split() if re.fullmatch(r'[0-9a-f]+', x))
    hit = seen & leaders; union |= hit; hits[m.group(1)] = sorted(hit)
    f = re.search(r'FAULT[^\n]*', out)
    print('%-12s returned=%s leaders hit %d%s' % (m.group(1), m.group(2), len(hit), ('  ' + f.group(0)[:80]) if f else ''))
print('UNION %d of %d leaders' % (len(union), len(leaders)))
import json; json.dump(hits, open(D + '/_hits.json', 'w'))
open(D + '/_unhit.txt', 'w').write(' '.join('%x' % a for a in sorted(leaders - union)) + '\n')
