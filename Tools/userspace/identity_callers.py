#!/usr/bin/env python3
"""identity_callers.py STOCK_BINARY NAME:ADDR[,NAME:ADDR...]|@FILE(tsv name<TAB>addr) - static caller scan of the stock for functions fixed by the #324 identity / r3 fixers.
Per function: direct callers (every `bl` / `b` word of the stock __TEXT whose target is the address), for each the next instructions until r3 is redefined or a call/return:
READS (an instruction reads r3 before it is overwritten), IGNORES, or TAIL (a `b` out of a function: the value goes to OUR caller, unknown); raw 32-bit data words equal to the address
(vtables, function-pointer tables, branch islands). Verdict: READ = at least one direct caller reads r3; NONE_READ = direct callers exist and none reads r3 (static, stock only);
INDIRECT_ONLY = no direct caller, only data references: 'indirect callers not established'; UNREFERENCED = neither."""
import sys, struct, collections
sys.path.insert(0, __import__('os').path.dirname(__import__('os').path.abspath(__file__)))
import stock_words, capstone
SW = stock_words.StockWords(sys.argv[1]); md = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32 | capstone.CS_MODE_BIG_ENDIAN); md.detail = False
arg = sys.argv[2]
fns = []
if arg.startswith('@'):
    for l in open(arg[1:]):
        q = l.rstrip('\n').split('\t')
        if len(q) >= 2: fns.append((q[0], int(q[1], 16)))
else:
    for s in arg.split(','): n, a = s.rsplit(':', 1); fns.append((n, int(a, 16)))
tgt = {a for n, a in fns}
words = []                                       # (addr, word) of the whole file image (all segments)
for vm, sz, fo in SW.segs:
    for o in range(0, sz - 3, 4): words.append((vm + o, struct.unpack('>I', SW.raw[fo + o:fo + o + 4])[0]))
direct = collections.defaultdict(list); data = collections.defaultdict(int)
texts = [(vm, vm + sz) for vm, sz, fo in SW.segs[:1]]    # __TEXT
wd = dict(words)
for a, w in words:
    op = w >> 26
    if op == 18 and not (w & 2):                 # b / bl, relative
        off = w & 0x03fffffc
        if off & 0x02000000: off -= 0x04000000
        t = (a + off) & 0xffffffff
        if t in tgt and texts[0][0] <= a < texts[0][1]: direct[t].append((a, bool(w & 1)))
    if w in tgt and a % 4 == 0: data[w] += 1
DEST_FIRST = {'lwz', 'lbz', 'lhz', 'lha', 'li', 'lis', 'mr', 'addi', 'addis', 'ori', 'oris', 'andi.', 'rlwinm', 'rlwimi', 'clrlwi', 'srawi', 'slwi', 'srwi', 'extsb', 'extsh', 'add', 'subf', 'sub', 'neg', 'lfs', 'lfd', 'mfspr', 'mflr', 'mfcr', 'lwzx', 'mulli', 'mullw', 'and', 'or', 'xor', 'xori', 'cntlzw', 'lwzu', 'lbzx', 'lhzx', 'lwarx', 'divw', 'divwu', 'subfic', 'addic', 'addic.', 'addze', 'nor', 'andc', 'orc', 'slw', 'srw', 'sraw', 'subfc', 'subfe', 'adde', 'subf.', 'add.', 'mr.', 'mullw.', 'lmw'}
def reads_r3(a):
    seen = 0
    for k in range(1, 9):
        w = wd.get(a + 4 * k)
        if w is None: return 'IGNORES'
        ins = list(md.disasm(w.to_bytes(4, 'big'), a + 4 * k))
        if not ins: continue
        i = ins[0]; mn, ops = i.mnemonic, [x.strip() for x in i.op_str.split(',')]
        if mn in ('bl', 'bctrl', 'blrl', 'bla'): return 'IGNORES'
        if mn == 'blr': return 'IGNORES'
        if mn.startswith('b') and mn not in ('blr',) and not mn.startswith('bc') and ops and (mn == 'b'): return 'TAIL'
        rs = [x for x in ops]
        import re
        regs = [re.findall(r'\br3\b', x) for x in rs]
        if mn in DEST_FIRST:
            if any(regs[1:]): return 'READS'
            if regs and regs[0]: return 'IGNORES'          # r3 overwritten first
        elif any(regs): return 'READS'                    # stores, compares, branches, mtctr ... use r3 as a source
        if mn.startswith('b'): return 'IGNORES'
    return 'IGNORES'
for n, a in fns:
    d = direct.get(a, [])
    calls = [(s, reads_r3(s)) for s, isl in d if isl]; tails = [s for s, isl in d if not isl]
    nr = sum(1 for s, r in calls if r == 'READS'); nt = len([1 for s, r in calls if r == 'TAIL'])
    if nr: v = 'READ'
    elif calls: v = 'NONE_READ' + ('+TAILCALLERS' if tails or nt else '')
    elif tails: v = 'TAILCALLED_ONLY'
    elif data.get(a): v = 'INDIRECT_ONLY'
    else: v = 'UNREFERENCED'
    print('%s\t%s\t0x%x\tcalls=%d reads=%d tail_branches=%d data_refs=%d' % (v, n, a, len(calls), nr, len(tails), data.get(a, 0)))
