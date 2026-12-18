#!/usr/bin/env python3
"""mock_inventory.py STOCK_GLDRIVER PROOF_LEDGER.tsv EXTENT.tsv OUTDIR [--states NO-EVIDENCE,NOT-ESTABLISHED]  - static import inventory for the mock+fault harness.
For every GLDriver ledger row in the given states: the imports it calls (direct `bl` to a symbol stub of the stock image) and the imports reachable through internal `bl` callees
(transitive, cycle-safe), indirect calls (`bctrl`/`bctr` through CTR = function pointer / vtable: not resolved statically), and lock/atomic markers (concurrency list).
Extent = distance to the next function start (ledger rows), as in the proof ledger's true-extent rule.  Output OUTDIR/inventory.tsv, import_classes.tsv, concurrency.tsv, summary.txt.
Static only: a `bl` into the middle of a stub, a tail-call `b` to a stub (listed as TAIL), and calls through vtables are listed as such, never guessed."""
import sys, os, re, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil
from capstone import Cs, CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN
img_p, led_p, ext_p, out = sys.argv[1:5]
states = set((sys.argv[sys.argv.index('--states') + 1] if '--states' in sys.argv else 'NO-EVIDENCE,NOT-ESTABLISHED').split(','))
m = machoutil.load(img_p)
# stubs: sections of type 8 (symbol_stubs) or pic stubs; r1 = first indirect index, r2 = stub size
stub = {}
for s in m.secs:
    if (s['flags'] & 0xff) == 8 and s['r2']:
        for i in range(s['size'] // s['r2']):
            ind = m.indirect[s['r1'] + i] if s['r1'] + i < len(m.indirect) else None
            if ind is not None and ind < len(m.syms):
                stub[s['addr'] + i * s['r2']] = m.syms[ind]['name'].lstrip('_')
text = [s for s in m.secs if s['name'] == '__text'][0]
rows = []
for l in open(led_p):
    p = l.rstrip('\n').split('\t')
    if l.startswith('#') or p[0] != 'GLDriver': continue
    rows.append(dict(name=p[1], addr=int(p[2], 16), size=int(p[3]), state=p[5], head=p[11]))
gap = {}
for l in open(ext_p):
    p = l.rstrip('\n').split('\t')
    if l.startswith('#') or p[0] != 'GLDriver': continue
    gap[int(p[1], 16)] = int(p[4])
starts = sorted(set(r['addr'] for r in rows))
md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
byaddr = {r['addr']: r for r in rows}
info = {}
def scan(r):
    a = r['addr']; n = gap.get(a, r['size']) or r['size']
    code = m.read(a, n)
    d = dict(imports=collections.Counter(), calls=set(), bctrl=0, tail=set(), words=n // 4)
    for ins in md.disasm(code, a):
        if ins.mnemonic in ('bl', 'b') and ins.op_str.startswith('0x'):
            t = int(ins.op_str, 16)
            inside = a <= t < a + n
            if t in stub: (d['imports'].update([stub[t]]) if ins.mnemonic == 'bl' else d['tail'].add(stub[t]))
            elif t in byaddr and not inside:
                (d['calls'].add(t) if ins.mnemonic == 'bl' else d['tail'].add('fn:%x' % t))
        elif ins.mnemonic in ('bctrl', 'bctr'):
            d['bctrl'] += 1
    return d
for r in rows: info[r['addr']] = scan(r)
def closure(a, seen):
    if a in seen: return set(), 0
    seen.add(a); imp = set(info[a]['imports']) | {t for t in info[a]['tail'] if not t.startswith('fn:')}; bc = info[a]['bctrl']
    for c in info[a]['calls'] | {int(t[3:], 16) for t in info[a]['tail'] if t.startswith('fn:') and int(t[3:], 16) in info}:
        if c in info:
            i2, b2 = closure(c, seen); imp |= i2; bc += b2
    return imp, bc
def klass(n):
    if re.match(r'IO|io_', n): return 'iokit'
    if re.match(r'mach_|vm_|task_|host_|semaphore|thread_|bootstrap', n): return 'mach'
    if re.match(r'malloc|calloc|realloc|free|valloc|posix_memalign', n): return 'alloc'
    if re.match(r'pthread|OSAtomic|OSSpin|lck|_spin|dispatch', n): return 'lock'
    if re.match(r'mem|str|sprintf|snprintf|printf|fprintf|vsnprintf|sscanf|atoi|strtol|qsort|bsearch', n): return 'libc-str'
    if re.match(r'sin|cos|tan|pow|sqrt|exp|log|floor|ceil|fabs|fmod|atan|asin|acos|ldexp|frexp|modf|rint', n): return 'libm'
    if re.match(r'NS|CF|objc', n): return 'cf-objc'
    if re.match(r'open|close|read|write|mmap|munmap|ioctl|stat|fstat|getenv|sysctl|fopen|fclose|usleep|sleep|abort|exit|atexit|__cxa|signal|getpid|time|gettimeofday', n): return 'os'
    if re.match(r'gl|PP|Sh|dyld|__dyld', n): return 'gl-lib'
    return 'other'
os.makedirs(out, exist_ok=True)
cc = collections.Counter(); conc = []; nohead = []
with open(out + '/inventory.tsv', 'w') as f:
    f.write('#function\tstock_addr\tstate\textent_words\tdirect_imports\ttransitive_imports\tclasses\tbctrl_direct\tbctrl_trans\ttail\n')
    for r in rows:
        if r['state'] not in states: continue
        d = info[r['addr']]; imp, bc = closure(r['addr'], set())
        cl = sorted({klass(i) for i in imp})
        for c in (cl or ['none']): cc[(r['state'], c)] += 1
        if 'lock' in cl: conc.append((r['name'], r['addr'], ','.join(sorted(i for i in imp if klass(i) == 'lock'))))
        f.write('%s\t0x%x\t%s\t%d\t%s\t%s\t%s\t%d\t%d\t%s\n' % (r['name'], r['addr'], r['state'], d['words'], ','.join(sorted(d['imports'])), ','.join(sorted(imp)), ','.join(cl) or 'none', d['bctrl'], bc, ','.join(sorted(d['tail']))))
with open(out + '/import_classes.tsv', 'w') as f:
    f.write('#state\tclass\trows\n')
    for (s, c), n in sorted(cc.items()): f.write('%s\t%s\t%d\n' % (s, c, n))
with open(out + '/concurrency.tsv', 'w') as f:
    f.write('#function\tstock_addr\tlock_imports\n')
    for n, a, i in conc: f.write('%s\t0x%x\t%s\n' % (n, a, i))
allimp = collections.Counter()
for r in rows:
    if r['state'] in states:
        for i in info[r['addr']]['imports']: allimp[i] += 1
open(out + '/summary.txt', 'w').write('rows in states %s: %d; stubs resolved: %d\nrows by class (any reachable import of the class):\n%s\ntop direct imports:\n%s\n' % (
    sorted(states), sum(1 for r in rows if r['state'] in states), len(stub), '\n'.join('  %s %s %d' % (s, c, n) for (s, c), n in sorted(cc.items())), '\n'.join('  %5d %s' % (n, i) for i, n in allimp.most_common(60))))
print(open(out + '/summary.txt').read())
