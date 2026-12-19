#!/usr/bin/env python3
"""classify12.py (fork F, Dec 19): classify every non-SAME detail line of the 12 glprog DEVIATION-TESTED rows (+TParseContext::error) from callflow rev12.
a = same callee and the head's constant argument string occurs in the stock function's own string constants (stock selects it in a switch arm and merges the sites);
b = documented deviation (D15 / backport #15: gl2_* functions); u = UNRESOLVED/VALUE not decided by callflow (no claim); c = stock-only or head-only site with no explanation."""
import sys, re, struct, collections
sys.path.insert(0, '.')
import callflow as cf
R12 = sys.argv[1]
ROWS = 'OutputConstantUnion ParseAggregate ParseSymbol TGenericLinker__CollectClientAttributeBindings TIntermediate__addBinaryMath TIntermediate__addConversion TIntermediate__addUnaryMath TIntermediate__promoteConstantUnion TParseContext__addConstVectorNode TParseContext__arraySetMaxSize TParseContext__extensionErrorCheck _ShCompile TParseContext__error'.split()
S = cf.Img(cf.IMG + 'stock_libGLProgrammability.dylib', True); H = cf.Img(cf.IMG + 'head_glprog', False)
ledger = {}
for l in open(cf.LEDGER):
    p = l.rstrip('\n').split('\t')
    if p[0] == 'libGLProgrammability' and p[1] in ROWS: ledger[p[1]] = (int(p[2], 16), int(p[3]))
te = {}
for l in open(R12 + '/trueextent_ALL.tsv'):
    p = l.rstrip('\n').split('\t')
    if p[0] == 'libGLProgrammability': te[p[1]] = int(p[4])
hidx = cf.build_head_index(H)
def cstr(img, a):
    d = img.read(a, 200)
    if not d: return None
    s = d.split(b'\0')[0]
    return s if 2 <= len(s) < 150 and all(32 <= c < 127 or c in (9, 10) for c in s) else None
def stock_strings(sa, size):
    ins = cf.decode(S, sa, sa + size); res = {}
    base = None
    for a in sorted(ins):
        if ins[a].m in ('bdnzl', 'bcl'): base = a + 4; break
    for a in sorted(ins):
        i = ins[a]
        if i.m == 'addis' and len(i.ops) == 3 and i.ops[1] == 'r31' and base:
            hi = cf.num(i.ops[2]); rd = i.ops[0]
            for b in range(1, 6):
                j = ins.get(a + 4 * b)
                if j is not None and j.m == 'addi' and j.ops[1] == rd:
                    v = (base + (hi << 16) + cf.num(j.ops[2])) & 0xffffffff; s = cstr(S, v)
                    if s: res.setdefault(s, []).append((a, a + 4 * b))
    return res
out = ['corpus\trow\thead_site\thead_callee\tclass\tevidence']
cnt = collections.Counter()
det = collections.defaultdict(list)
for l in open(R12 + '/callflow_ALL.tsv'):
    p = l.rstrip('\n').split('\t')
    if p[0] == 'libGLProgrammability' and p[1] in ROWS and p[2] != 'SAME-FLOW': det[p[1]].append(p)
for r in ROWS:
    sa, size = ledger[r]; tsize = te.get(r, size)
    strs = stock_strings(sa, max(tsize, size))
    for p in det[r]:
        site0, why, sf, hf = p[3], p[4], (p[5] if len(p) > 5 else ''), (p[6] if len(p) > 6 else '')
        mm = re.match(r'(\S+)\s+(.*)$', site0); addr_, cal = (mm.group(1), mm.group(2)) if mm else (site0, '')
        hs = addr_.split('/')[-1]
        callee = re.sub(r'^\(fn |\)$', '', cal) if cal.startswith('(fn') else cal
        m = re.match(r"\(str (b'.*')\)$", hf) if False else None
        # forms: reg column p[5]=why ; p[6]=stock_form ; p[7]=head_form  (site pairs) or 'stock-only site'/'head-only site' in p[5]
        if 'only site' in why or 'only site' in sf:
            side = 'stock-only' if 'stock-only' in (why + sf) else 'head-only'
            if callee.startswith('gl2_'): c, ev = 'b', 'D15 / backport #15: %s is the non-square-matrix pre-pass / attribute binding (corpus part_027.c; deviations register D15)' % callee
            else: c, ev = 'c', '%s %s: no explanation found (no inline-equivalence or documented deviation shown)' % (side, callee[:60])
        elif callee.startswith('ZN13TInfoSinkBase6appendEPKc'):
            m = re.search(r"str (b'(?:[^'\\]|\\.)*')", hf)
            if m:
                import ast; s = ast.literal_eval(m.group(1))
                if s in strs: c, ev = 'a', 'head string %r is one of stock\'s own string constants in this function (stock %s, load at %s): stock selects the prefix in its switch arm and merges the sites' % (s[:30], 'merged site ' + hs, ','.join('%x-%x' % x for x in strs[s][:2]))
                else: c, ev = 'u', 'head string %r not found among stock string constants of the function' % s[:30]
            else: c, ev = 'u', 'append argument not a constant on the head side: %s' % hf[:50]
        elif 'VALUE' in why and 'gl2_prepassStrings' in hf: c, ev = 'b', 'D15 / backport #15: head passes the rewritten strings from gl2_prepassStrings to PaParseStrings (stock passes the originals)'
        else: c, ev = 'u', '%s %s stock=%s head=%s (callflow UNRESOLVED/VALUE not decided)' % (why, callee[:40], sf[:50], hf[:50])
        cnt[(r, c)] += 1
        out.append('\t'.join(['libGLProgrammability', r, hs, callee[:70], c, ev]))
open(R12 + '/CLASSIFY_12_glprog.tsv', 'w').write('\n'.join(out) + '\n')
for k, v in sorted(cnt.items()): print(k, v)
