#!/usr/bin/env python3
"""ppc_sibcall_stack_scan.py FILE: find functions that store to d(r1) with d >= framesize+0x38 (the caller's stack-argument words) in the few instructions BEFORE popping their own frame
(addi r1,r1,N) and leaving through bctr/b (a sibling call that passes stack args in the caller's frame).  Uses macho_ppc_dis.load(); symbols as function bounds.  Stock Exec does a normal bctrl+blr instead (no hit)."""
import sys, re, struct, importlib.util, capstone
spec = importlib.util.spec_from_file_location('md', __file__.rsplit('/', 1)[0] + '/macho_ppc_dis.py'); src = open(__file__.rsplit('/', 1)[0] + '/macho_ppc_dis.py').read().replace('\nmain()\n', '\n')
ns = {'__name__': 'md'}; exec(compile(src, 'md', 'exec'), ns)
d, segs, syms = ns['load'](sys.argv[1]); cs = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32 + capstone.CS_MODE_BIG_ENDIAN)
addrs = [a for a, n in syms]; hits = 0; nf = 0
for k, (a, n) in enumerate(syms):
    end = addrs[k+1] if k + 1 < len(addrs) else a + 4096; end = min(end, a + 20000)
    try: o = ns['off'](segs, a)
    except KeyError: continue
    ins = list(cs.disasm(d[o:o+(end-a)], a)); fs = None; stores = []
    for i, x in enumerate(ins):
        if x.mnemonic == 'stwu' and x.op_str.startswith('r1, -') and fs is None: fs = int(re.match(r'r1, -(\S+)\(r1\)', x.op_str).group(1), 0); nf += 1; continue
        m = re.match(r'(st\w+) \S+, (-?\S+)\(r1\)$', x.mnemonic + ' ' + x.op_str)
        if fs and m and m.group(1) != 'stwu':
            dd = int(m.group(2), 0)
            if dd >= fs + 0x38: stores.append((i, x, dd - fs))
        if fs and x.mnemonic == 'addi' and x.op_str == 'r1, r1, %#x' % fs:
            near = [s for s in stores if i - s[0] <= 40]
            tail = any(y.mnemonic in ('bctr', 'b') for y in ins[i:i+30])
            if near and tail:
                hits += 1; print('SIBCALL-STACKARG %s %08x %s: ' % (sys.argv[1].split('/')[-2] + '/' + sys.argv[1].split('/')[-1], a, n) + ', '.join('%08x %s %s (caller sp+%#x)' % (s[1].address, s[1].mnemonic, s[1].op_str, s[2]) for s in near)); break
print('# %s: %d functions with a frame, %d hits' % (sys.argv[1].split('/')[-2] + '/' + sys.argv[1].split('/')[-1], nf, hits))
