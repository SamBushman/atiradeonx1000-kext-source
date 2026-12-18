#!/usr/bin/env python3
"""nohead_classify.py STATIC_DIR HEAD_DIR OUT.tsv - for every row the static tier marks NO-HEAD (proof_inputs/static/<corpus>.tsv, class column 8): does the HEAD image have the function
under another name?  Matches (in order): EXACT (same symbol, with/without leading underscore); DEMANGLED (head symbol demangled by c++filt and rewritten Class::method(args) -> Class__method, also
operator/dtor/ctor variants, compared with the stock/corpus row name); SUFFIX (same name + a numeric/uniquifier suffix, e.g. _dyld_func_lookup_call_97b85470 vs _dyld_func_lookup_call_*);
otherwise NO-SYMBOL.  NO-SYMBOL rows are then split by the stock's own callers: CALLED = at least one `bl` in the stock __text targets the function (so the head either inlined it or lost it:
a finding), UNCALLED = no direct caller (entry/exported/vtable-reached/dead: not established).  Inlined is NEVER asserted here: only the head symbol table and stock call sites are read."""
import sys, os, re, subprocess, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil
from capstone import Cs, CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN
sd, hd, out = sys.argv[1:4]
IMG = {'GLDriver': 'gld_ATIRadeonX1000GLDriver', 'GA': 'ga_ATIRadeonX1000GA', 'VA': 'va_ATIRadeonX1000VADriver', 'libGLProgrammability': 'libGLProgrammability.dylib', 'libGL': 'libGL.dylib', 'GLEngine': 'gleng_GLEngine'}
STOCK = {k: os.path.expanduser('~/g5logs/proof_ledger/data/stock/' + v) for k, v in IMG.items()}
md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
def demangle(names):
    p = subprocess.run(['c++filt'], input='\n'.join(n[1:] if n.startswith('__Z') else n for n in names), capture_output=True, text=True)
    return p.stdout.split('\n')
def norm(d):
    d = re.sub(r'\(.*$', '', d); d = re.sub(r'<[^<>]*>', '', d); d = d.replace('::~', '__dtor_').replace('::operator', '__operator')
    return d.replace('::', '__').replace(' ', '').lstrip('_')
res = []
for corp, f in IMG.items():
    sp = os.path.join(sd, corp + '.tsv')
    if not os.path.exists(sp): continue
    rows = [l.rstrip('\n').split('\t') for l in open(sp) if not l.startswith('#')]
    rows = [r for r in rows if r[7] == 'NO-HEAD']
    if not rows: continue
    h = machoutil.load(os.path.join(hd, f)); hs = [s['name'] for s in h.syms if s['sect'] and (s['type'] & 0xe) == 0xe]
    dem = demangle(hs); hmap = collections.defaultdict(list)
    for n, d in zip(hs, dem):
        hmap[n.lstrip('_')].append(n); hmap[norm(d)].append(n)
    hbase = collections.defaultdict(list)
    for k in list(hmap): hbase[re.sub(r'_[0-9a-f]{6,8}$', '', k)].append(k)
    st = machoutil.load(STOCK[corp])
    text = [s for s in st.secs if s['name'] == '__text'][0]
    callers = collections.Counter()
    for ins in md.disasm(st.read(text['addr'], text['size']), text['addr']):
        if ins.mnemonic in ('bl', 'b') and ins.op_str.startswith('0x'): callers[int(ins.op_str, 16)] += 1
    for r in rows:
        name, addr = r[1], int(r[2], 16)
        k = name.lstrip('_')
        if k in hmap: cl = 'EXACT'; how = hmap[k][0]
        elif norm(k) in hmap: cl = 'DEMANGLED'; how = hmap[norm(k)][0]
        elif re.sub(r'_[0-9a-f]{6,8}$', '', k) in hbase and re.search(r'_[0-9a-f]{6,8}$', k): cl = 'SUFFIX'; how = hbase[re.sub(r'_[0-9a-f]{6,8}$', '', k)][0]
        else:
            cl = 'NO-SYMBOL-CALLED' if callers[addr] else 'NO-SYMBOL-UNCALLED'; how = ''
        res.append((corp, name, '0x%x' % addr, r[3], cl, how, callers[addr]))
with open(out, 'w') as o:
    o.write('#corpus\tfunction\tstock_addr\tsize\tclass\thead_symbol\tstock_direct_callers\n')
    for x in res: o.write('\t'.join(map(str, x)) + '\n')
c = collections.Counter((x[0], x[4]) for x in res)
for k, v in sorted(c.items()): print(v, *k)
print(len(res), 'NO-HEAD rows')
