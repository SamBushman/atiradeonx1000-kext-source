#!/usr/bin/env python3
"""classify_rows.py ROWLIST CALLFLOW_ALL TRUEEXTENT OUT (fork F, Dec 19): per-site classification of the rev12 detail lines of the listed rows (corpus<TAB>row...).
a = same string/constant: the stock and head argument forms are the same set of constants once each address constant is read as a C string in its own image
    (or: stock form TOP, head form a string that is one of the stock function's own string constants)
b = documented deviation: callee or row named in the deviation registers / gl2_* (backport #15)
c = none shown: stock-only / head-only site, or forms fully resolved on both sides and unequal; no explanation found
u = undecided (callflow could not resolve); column `undecided_by` says why: TOP, phi/loop, sel-of-unresolved, call-result, fp-expr, indirect-callee, other"""
import sys, re, ast, collections
sys.path.insert(0, '.')
import callflow as cf
rowlist, cfall, tefile, outf = sys.argv[1:5]
rows = [tuple(l.rstrip('\n').split('\t')[:2]) for l in open(rowlist) if l.strip()]
IM = {}
def img(c):
    if c not in IM: IM[c] = (cf.Img(cf.IMG + cf.CORP[c][0], True), cf.Img(cf.IMG + cf.CORP[c][1], False))
    return IM[c]
led = {}
for l in open(cf.LEDGER):
    p = l.rstrip('\n').split('\t')
    if len(p) > 3 and not l.startswith('#'): led[(p[0], p[1])] = (int(p[2], 16), int(p[3]))
te = {}
for l in open(tefile):
    p = l.rstrip('\n').split('\t')
    if len(p) > 4 and p[0] != 'corpus':
        try: te[(p[0], p[1])] = int(p[4])
        except ValueError: pass
DEV = ''.join(open('/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs/' + f, errors='replace').read() for f in ('deviations_register_g324_snapshot.tsv', 'deviations_credited.tsv', 'documented_deviation_unobservable.tsv'))
def cstr(im, a):
    try: d = im.read(a, 160)
    except Exception: return None
    if not d: return None
    s = d.split(b'\0')[0]
    return s if 2 <= len(s) < 150 and all(32 <= c < 127 or c in (9, 10) for c in s) else None
def consts(form):
    out = set(); 
    for m in re.finditer(r"\('c', (\d+)\)", form): out.add(int(m.group(1)))
    for m in re.finditer(r"^\(c (\d+)\)$", form): out.add(int(m.group(1)))
    strs = set()
    for m in re.finditer(r"\(str (b'(?:[^'\\]|\\.)*')\)", form):
        try: strs.add(ast.literal_eval(m.group(1)))
        except Exception: pass
    return out, strs
def evalconst(form):
    # (lin K (((sel frozenset({('c', a), ('c', b)})) C))) or (lin K (((c N) C))) -> set of ints; None if not that shape
    m = re.fullmatch(r"\(lin (-?\d+) \(\(\((sel frozenset\(\{(?:\('c', -?\d+\)(?:, )?)+\}\)|c -?\d+)\) (-?\d+)\)\)\)", form)
    if not m: return None
    k, x, co = int(m.group(1)), m.group(2), int(m.group(3))
    vals = [int(v) for v in re.findall(r"-?\d+", x)]
    return set((k + co * v) & 0xffffffff for v in vals)
def resolve(im, form):
    cs, ss = consts(form)
    if not cs and not ss: return None
    if re.search(r"TOP|phi|\('arg'|\(arg|\(ld |\(res |\(lin |\(op ", re.sub(r"\('c', \d+\)", '', form)) and not form.startswith(('(sel frozenset({(\'c\'', '(str', '(c ')): return None
    r = set(('s', s) for s in ss)
    for c in cs:
        s = cstr(im, c)
        r.add(('s', s) if s else ('n', c))
    return r
def stock_strings(c, row):
    S = img(c)[0]; a, n = led[(c, row)]; n = te.get((c, row), n); ins = cf.decode(S, a, a + max(n, led[(c, row)][1])); res = {}; base = None
    for x in sorted(ins):
        if ins[x].m in ('bdnzl', 'bcl'): base = x + 4; break
    for x in sorted(ins):
        i = ins[x]
        if i.m == 'addis' and len(i.ops) == 3 and i.ops[1] == 'r31' and base:
            hi = cf.num(i.ops[2]); rd = i.ops[0]
            for b in range(1, 6):
                j = ins.get(x + 4 * b)
                if j is not None and j.m == 'addi' and j.ops[1] == rd:
                    v = (base + (hi << 16) + cf.num(j.ops[2])) & 0xffffffff; s = cstr(S, v)
                    if s: res.setdefault(s, []).append((x, x + 4 * b))
    return res
def why_undecided(st, sf, hf, site):
    f = sf + ' ' + hf
    if site == 'phi' or st.startswith('UNRESOLVED:phi'): return 'loop phi-update (phi/loop-carried value)'
    if sf.startswith('TOP') or hf.startswith('TOP') or sf == 'TOP' or hf == 'TOP': return 'TOP (value not tracked)'
    if 'indirect' in site: return 'indirect callee (bctrl target not resolved)'
    if ':f' in st or 'fp' in f or 'fmul' in f or 'fsub' in f: return 'floating-point expression'
    if '(res (' in f: return 'call result (value returned by a callee)'
    if 'phi' in f: return 'phi'
    if 'sel frozenset' in f: return 'selection of values (sel) not reducible to equal sets'
    return 'other symbolic forms differ'
det = collections.defaultdict(list)
for l in open(cfall):
    p = l.rstrip('\n').split('\t')
    if len(p) >= 4 and p[0] != 'corpus' and (p[0], p[1]) in set(rows) and p[2] != 'SAME-FLOW' or (len(p) >= 4 and (p[0], p[1]) in set(rows) and p[3]): det[(p[0], p[1])].append(p)
verd = {}
for l in open(cfall):
    p = l.rstrip('\n').split('\t')
    if len(p) > 3: verd[(p[0], p[1])] = p[2]
out = ['corpus\trow\tsite\tcallee_or_loop\tclass\tundecided_by\tevidence']
cnt = collections.Counter()
for c, r in rows:
    try: ss = stock_strings(c, r) if (c, r) in led else {}
    except Exception: ss = {}
    S, H = img(c)
    lines = det.get((c, r), [])
    if not lines: out.append('\t'.join([c, r, '-', '-', 'u', 'no detail line in callflow_ALL', 'verdict %s with no site lines' % verd.get((c, r), '?')])); cnt['u'] += 1
    for p in lines:
        site0 = p[3]; reg = p[4] if len(p) > 4 else ''; sf = p[5] if len(p) > 5 else ''; hf = p[6] if len(p) > 6 else ''
        mm = re.match(r'(\S+)\s+(.*)$', site0); a_, cal = (mm.group(1), mm.group(2)) if mm else (site0, '')
        if site0 == 'phi': cal = reg + ' ' + sf[:40]
        callee = re.sub(r'^\(fn |\)$', '', cal) if cal.startswith('(fn') else cal
        cl = ucause = ev = ''
        if 'only site' in (reg + sf) or 'only site' in hf or sf.endswith('only site'):
            side = 'stock-only' if 'stock-only' in (reg + sf + hf) else 'head-only'
            if callee.startswith('gl2_') or (callee and callee in DEV): cl, ev = 'b', 'callee %s named in the deviation registers / backport #15' % callee
            else: cl, ev = 'c', '%s site, no inline-equivalence or documented deviation shown' % side
        elif site0 == 'phi' or reg.startswith('UNRESOLVED:phi'):
            cl, ucause, ev = 'u', why_undecided(reg, sf, hf, 'phi'), 'loop phi-update not resolved by callflow (%s)' % (sf + ' | ' + hf)[:120]
        else:
            rs, rh = resolve(S, sf), resolve(H, hf)
            es, eh = evalconst(sf), evalconst(hf)
            m = re.search(r"str (b'(?:[^'\\]|\\.)*')", hf)
            if es is not None and eh is not None and es == eh:
                cl, ev = 'a', 'both sides evaluate to the same constant set %s (stock %s ; head %s)' % (sorted(es)[:6], sf[:50], hf[:50])
            elif rs is not None and rh is not None and rs == rh:
                cl, ev = 'a', 'same set of constants/strings on both sides: %s' % sorted(str(x[1])[:40] for x in rs)[:4]
            elif m and (sf == 'TOP' or sf.startswith('TOP')) and ast.literal_eval(m.group(1)) in ss:
                s = ast.literal_eval(m.group(1)); cl, ev = 'a', 'head string %r is one of the stock function\'s own string constants (stock load %s); stock arg is TOP' % (s[:30], ','.join('%x-%x' % x for x in ss[s][:2]))
            elif rs is not None and rh is not None and rs != rh and not any(x[0] == 'n' for x in rs | rh):
                cl, ev = 'c', 'both sides resolve to string sets and differ: stock %s head %s' % (sorted(str(x[1])[:24] for x in rs)[:3], sorted(str(x[1])[:24] for x in rh)[:3])
            else: cl, ucause, ev = 'u', why_undecided(reg, sf, hf, site0), 'stock %s | head %s' % (sf[:60], hf[:60])
        cnt[cl] += 1
        out.append('\t'.join([c, r, a_, callee[:70], cl, ucause, ev]))
open(outf, 'w').write('\n'.join(out) + '\n')
print(dict(cnt), 'lines', len(out) - 1, 'rows', len(rows))
