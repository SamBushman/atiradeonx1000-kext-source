#!/usr/bin/env python3
"""prune_stack_notes.py SPEC_DIR CMDS_TSV STOCK_MACHO : for each spec with a STACK-DEPENDENT line, replay in the emulator (selfcheck_specs, SC_STACKREAD, stack fill 5a and 00) and keep only the listed bytes that the replay actually READS UNWRITTEN. Bytes the path never reads before writing (e.g. the register-parameter home words the prologue stores first) are dropped: a poke there is overwritten or irrelevant. A spec with no byte left loses its STACK-DEPENDENT line (STACK-BYTES-NOT-NEEDED)."""
import sys, os, re, subprocess
D, cmds, stock = sys.argv[1:4]; here = os.path.dirname(os.path.abspath(__file__))
reads = {}
for fill in ('5a', '00'):
    env = dict(os.environ, SC_STACKREAD='1', SC_FILL=fill)
    r = subprocess.run([sys.executable, here + '/selfcheck_specs.py', D, cmds, stock], env=env, capture_output=True, text=True)
    for l in r.stderr.splitlines():
        m = re.match(r'UNWRITTEN-READS (\S+) ?(.*)', l)
        if m: reads.setdefault(m.group(1), set()).update(int(x, 16) for x in m.group(2).split())
n = 0
for l in open(cmds):
    p = l.split('\t'); sp = '%s_%s.spec' % (p[0], p[1]); f = os.path.join(D, sp)
    if not os.path.exists(f): continue
    s = open(f).read(); m = re.search(r'# STACK-DEPENDENT: (.*?entry\): )(.*?)( - a real run.*)\n', s)
    if not m or sp not in reads: continue
    items = m.group(2).split(); rd = reads[sp]
    keep = [x for x in items if int(x.split('=')[0], 16) in rd]
    if len(keep) == len(items): continue
    new = ('# STACK-DEPENDENT: ' + m.group(1) + ' '.join(keep) + m.group(3) + '\n') if keep else '# STACK-BYTES-NOT-NEEDED: the replay never reads these stack bytes before writing them (register-parameter home words are stored by the prologue first): not a dependency\n'
    open(f, 'w').write(s.replace(m.group(0), new, 1)); n += 1
print('pruned', n)
