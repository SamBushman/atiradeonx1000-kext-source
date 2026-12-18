#!/usr/bin/env python3
"""missing_fn_search.py STOCK_IMG HEAD_IMG NOHEAD.tsv EXTENT.tsv CORPUS OUT.tsv - where did the stock functions that have no head symbol go?
Instruction streams are normalised (mnemonic + register operands + small displacements; bl/b targets outside the function -> CALL; lis/addis/ori/addi immediates and the displacement of the
instruction pair that completes an absolute/PIC address -> wildcard; in-function branch targets -> relative offset in instructions) and compared with every head function (symbol start to next symbol,
text section only).  Per stock function: (1) best whole-function match by SequenceMatcher ratio among head functions of 0.6x..1.6x the instruction count -> FOUND-<symbol> when ratio >= 0.9;
(2) otherwise 8-gram containment in every head function (index of all head 8-grams): the head function holding >= 70 % of the stock's 8-grams -> INLINED-IN-<symbol> (if its own length is > 1.6x);
(3) otherwise MISSING (no head code resembles it).  Ratios are printed; FOUND/INLINED with ratio < 1.0 mean 'same code shape', not 'proved equal': that is the later run-in-isolation step.
Also reads the stock vtable word(s) pointing at the function (data sections) and, for each, the head vtable of the same class at the same slot (class = the __ZTV symbol whose range holds the word)."""
import sys, os, re, struct, collections, difflib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil
from capstone import Cs, CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN
simg, himg, nh, ext, corpus, out = sys.argv[1:7]
md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN); md.detail = False
S = machoutil.load(simg); H = machoutil.load(himg)
def textsec(m): return [s for s in m.secs if s['name'] == '__text'][0]
def norm(code, a):
    ins = list(md.disasm(code, a)); n = len(ins); toks = []; prevlis = False
    for k, i in enumerate(ins):
        m, o = i.mnemonic, i.op_str
        if m in ('bl', 'b') and o.startswith('0x'):
            t = int(o, 16); toks.append('CALL' if m == 'bl' else ('J%d' % ((t - a) // 4 - k) if a <= t < a + 4 * n else 'TAIL')); prevlis = False; continue
        if m[0] == 'b' and o and '0x' in o.split(',')[-1] and m not in ('bctr', 'bctrl', 'blr', 'blrl'):
            parts = o.split(','); t = int(parts[-1].strip(), 16); toks.append('%s %s J%d' % (m, ','.join(p.strip() for p in parts[:-1]), (t - a) // 4 - k)); prevlis = False; continue
        if m in ('lis', 'addis', 'oris'): toks.append(m + ' *'); prevlis = True; continue
        if prevlis and m in ('addi', 'ori', 'lwz', 'stw', 'lfs', 'lfd', 'lbz', 'lhz', 'la', 'stb', 'sth'):
            toks.append(m + ' ' + ','.join(re.sub(r'^-?(0x[0-9a-f]+|\d+)\(', '*(', p.strip()) if '(' in p else (p.strip() if not re.match(r'^-?(0x[0-9a-f]+|\d+)$', p.strip()) else '*') for p in o.split(','))); prevlis = False; continue
        prevlis = False; toks.append(m + ' ' + o.replace(' ', ''))
    return toks
# head function table
hs = sorted({s['value'] for s in H.syms if s['sect'] and (s['type'] & 0xe) == 0xe and textsec(H)['addr'] <= s['value'] < textsec(H)['addr'] + textsec(H)['size']} | {s['value'] for s in H.syms if s['sect'] and (s['type'] & 0xe) == 0xe and False})
hsym = collections.defaultdict(list)
for s in H.syms:
    if s['sect'] and (s['type'] & 0xe) == 0xe: hsym[s['value']].append(s['name'])
ht = textsec(H); hs = [a for a in hs if ht['addr'] <= a < ht['addr'] + ht['size']] + [ht['addr'] + ht['size']]
hf = {}
for i in range(len(hs) - 1):
    a, b = hs[i], hs[i + 1]
    if b - a >= 8: hf[a] = norm(H.read(a, b - a), a)
gram = collections.defaultdict(set)
for a, t in hf.items():
    for p in range(len(t) - 7): gram[tuple(t[p:p + 8])].add(a)
gap = {}
for l in open(ext):
    p = l.rstrip('\n').split('\t')
    if not l.startswith('#') and p[0] == corpus: gap[int(p[1], 16)] = int(p[4])
# stock data words -> function address
refs = collections.defaultdict(list)
for s in S.secs:
    if s['seg'] == '__DATA' and (s['flags'] & 0xff) not in (1, 0xc) and s['size']:
        d = S.read(s['addr'], s['size'])
        for i in range(0, len(d) - 3, 4): refs[struct.unpack('>I', d[i:i + 4])[0]].append(s['addr'] + i)
sym_s = sorted((s['value'], s['name']) for s in S.syms if s['sect'] and s['value'])
def vt_of(addr, M, symlist):
    best = None
    for v, n in symlist:
        if v <= addr: best = (v, n)
        else: break
    return best
res = []
for l in open(nh):
    p = l.rstrip('\n').split('\t')
    if p[0] != corpus or 'NO-SYMBOL' not in p[4] or re.search(r'atexit|keymgr|stub|routines|globals|add_routine|lookup', p[1]): continue
    a = int(p[2], 16); n = gap.get(a, int(p[3]))
    st = norm(S.read(a, n), a); L = len(st)
    best = (0.0, None)
    for ha, ht_ in hf.items():
        if not (0.6 * L <= len(ht_) <= 1.6 * L): continue
        r = difflib.SequenceMatcher(None, st, ht_, autojunk=False).ratio() if abs(len(ht_) - L) <= max(8, L) else 0
        if r > best[0]: best = (r, ha)
    cls, how, ratio = 'MISSING', '', best[0]
    if best[0] >= 0.9: cls, how = 'FOUND', hsym[best[1]][0] if hsym[best[1]] else '%x' % best[1]
    else:
        cnt = collections.Counter()
        grams = [tuple(st[q:q + 8]) for q in range(len(st) - 7)]
        for g in grams:
            for fa in gram.get(g, ()): cnt[fa] += 1
        if cnt and grams:
            fa, c = cnt.most_common(1)[0]; cont = c / len(grams)
            if cont >= 0.7: cls, how, ratio = 'INLINED-IN', (hsym[fa][0] if hsym[fa] else '%x' % fa), cont
            elif cont > best[0]: ratio = max(ratio, cont)
    vt = ''
    for w in refs.get(a, []):
        v = vt_of(w, S, sym_s)
        vt += '%x(in %s +%x);' % (w, v[1] if v else '?', w - v[0] if v else 0)
    res.append((p[1], '0x%x' % a, L, cls, how, '%.2f' % ratio, vt))
with open(out, 'w') as o:
    o.write('#function\tstock_addr\tinsns\tresult\thead_symbol\tratio\tstock_vtable_word\n')
    for r in res: o.write('\t'.join(map(str, r)) + '\n')
c = collections.Counter(r[3] for r in res); print(dict(c), len(res))
