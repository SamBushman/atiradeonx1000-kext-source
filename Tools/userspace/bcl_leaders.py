#!/usr/bin/env python3
"""bcl_leaders.py -- list the block leaders that exist only because of a PIC `bcl 20,31,.+4` (0x429f0005) in the STOCK images (fork H, Dec 19, coordinator ruling).
The instruction after the bcl is a leader in the CFG but is only the fall-through of the pair (taken and not-taken both land there): it cannot be skipped, and the coverage logger does not
log it. proof_ledger.py credits such a leader when the function's earlier uncovered leaders (below it) are empty, i.e. when the block holding the bcl was credited.
Output: Userspace/proof_inputs/bcl_fallthrough_leaders.tsv (corpus, leader, bcl_addr, image md5). Usage: bcl_leaders.py OUT.tsv"""
import sys, hashlib
sys.path.insert(0, '/home/sam/atiradeonx1000-kext-source/Tools/userspace')
import machoutil
H = '/home/sam/Documents/ATI-X1900-Decomp/tiger-hd-pull/'
IMG = {'libGLProgrammability': 'libGLProgrammability.dylib', 'libGL': 'libGL.dylib', 'GLEngine': 'GLEngine.bundle.bin', 'GLDriver': 'ATIRadeonX1000GLDriver.bundle.bin', 'GA': 'ATIRadeonX1000GA.plugin.bin', 'VA': 'ATIRadeonX1000VADriver.bundle.bin'}
out = ['#corpus\tleader\tbcl_addr\tstock_image_md5']
for c, fn in IMG.items():
    p = H + fn; md5 = hashlib.md5(open(p, 'rb').read()).hexdigest(); m = machoutil.load(p); n = 0
    for s in m.secs:
        if not s['size'] or not machoutil.is_code(s): continue
        d = m.read(s['addr'], s['size'])
        for o in range(0, len(d) - 3, 4):
            if d[o:o + 4] == b'\x42\x9f\x00\x05':
                a = s['addr'] + o; out.append('%s\t%x\t%x\t%s' % (c, a + 4, a, md5)); n += 1
    print(c, n, file=sys.stderr)
open(sys.argv[1], 'w').write('\n'.join(out) + '\n')
