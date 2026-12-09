#!/usr/bin/env python3 -I
"""Regenerate yyparse's tables (old bison 1.x layout: yytranslate kept, yyr1, yyr2, yydefact, yydefgoto, yypact, yypgoto, yytable, yycheck)
from the recovered grammar (../rules.py, ../gl.py) plus optional extension rules, using bison 3.8 only for the LALR(1) automaton.
usage: gen_tables.py OUTDIR [--ext]   (writes grammar.y, tables.json; --ext appends the OpenGL 2 backport rules)
"""
import sys, os, json, subprocess, collections, re
import xml.etree.ElementTree as ET
HERE = os.path.dirname(os.path.abspath(__file__)); YY = os.path.dirname(HERE)
exec(open(os.path.join(YY, 'gl.py')).read().replace('print(len(TOK))', ''))
exec(open(os.path.join(YY, 'rules.py')).read())
EXT = [  # appended after rule 215, keeping every stock rule number
 ('constructor_identifier', 'constructor_identifier LEFT_BRACKET constant_expression RIGHT_BRACKET'),     # 216 array constructor type float[3]
 ('constructor_identifier', 'constructor_identifier LEFT_BRACKET RIGHT_BRACKET'),                         # 217 unsized float[]
 ('postfix_expression', 'postfix_expression DOT FIELD_SELECTION LEFT_PAREN RIGHT_PAREN'),                  # 218 array.length()
 ('single_declaration', 'fully_specified_type IDENTIFIER LEFT_BRACKET RIGHT_BRACKET EQUAL initializer'),   # 219 float a[] = ...
 ('single_declaration', 'fully_specified_type IDENTIFIER LEFT_BRACKET constant_expression RIGHT_BRACKET EQUAL initializer'),  # 220 float a[3] = ...
]
def build(ext):
    G2 = []
    for l, rhs in G:
        for x in rhs:
            if x.startswith('@'): G2.append((x, []))
        G2.append((l, rhs))
    if ext:
        for l, r in EXT: G2.append((l, r.split()))
    return G2
def mk(x): return 'mid_' + x[1:] if x.startswith('@') else x
def write_y(G2, path):
    toks = [t for t in TOK if t not in ('$end', 'error', '$undefined')]
    with open(path, 'w') as f:
        f.write('%define lr.default-reduction most\n%expect 1\n%token ' + ' '.join(toks) + '\n%start translation_unit\n%%\n')
        for l, rhs in G2:
            f.write('%s : %s ;\n' % (mk(l), ' '.join(mk(x) for x in rhs) if rhs else '/* empty */'))
def automaton(ypath, xmlpath):
    subprocess.run(['bison', '-Wnone', '--xml=' + xmlpath, '-o', ypath + '.c', ypath], check=True, stderr=subprocess.DEVNULL)
    return ET.parse(xmlpath).getroot()
def tables(root, G2):
    ntok = len(TOK)
    sym = {}
    for t in root.iter('terminal'): sym[int(t.get('symbol-number'))] = t.get('name')
    nts = {}
    for n in root.iter('nonterminal'): sym[int(n.get('symbol-number'))] = n.get('name'); nts[n.get('name')] = int(n.get('symbol-number'))
    # nonterminal numbering for the tables: NTBASE + order of first LHS appearance (stable under extension)
    order = []
    for l, rhs in G2:
        if mk(l) not in order: order.append(mk(l))
    ntnum = {n: ntok + i for i, n in enumerate(order)}
    nstates = len(list(root.iter('state')))
    yyr1 = [0]; yyr2 = [0]
    for l, rhs in G2: yyr1.append(ntnum[mk(l)]); yyr2.append(len(rhs))
    tokidx = {t: i for i, t in enumerate(TOK)}
    final = None
    act = {}; defact = {}; gotos = collections.defaultdict(dict)
    st_num = {}
    for s in root.find('.//automaton').findall('state'):
        n = int(s.get('number')); a = {}; d = 0
        tr = s.find('actions/transitions')
        if tr is not None:
            for t in tr.findall('transition'):
                name = sym[int(t.get('symbol'))] if t.get('symbol').isdigit() else t.get('symbol')
                if t.get('type') == 'shift':
                    if name == '$end': final = n_target = int(t.get('state')); a[tokidx['$end']] = ('S', int(t.get('state')))
                    else: a[tokidx[name]] = ('S', int(t.get('state')))
                else: gotos[ntnum[name]][n] = int(t.get('state'))
        rd = s.find('actions/reductions')
        if rd is not None:
            for r in rd.findall('reduction'):
                if r.get('enabled') == 'false': continue
                if r.get('rule') == 'accept': continue
                rule = int(r.get('rule'))
                if r.get('symbol') == '$default': d = rule
                else: a[tokidx[r.get('symbol') if not r.get('symbol').isdigit() else sym[int(r.get('symbol'))]]] = ('R', rule)
        act[n] = a; defact[n] = d
    return dict(ntok=ntok, nstates=nstates, yyr1=yyr1, yyr2=yyr2, ntnum=ntnum, final=final, act=act, defact=defact, gotos=gotos)
def pack(T):
    FLAG = -32768
    ntok = T['ntok']; nst = T['nstates']; final = T['final']
    table = {}; check = {}; used_bases = set()
    pact = [FLAG] * nst
    def place(items):  # items: list of (offset, value, check)
        b = 0
        while True:
            if b not in used_bases and all((b + o) not in table for o, v, c in items): break
            b += 1
        used_bases.add(b)
        for o, v, c in items: table[b + o] = v; check[b + o] = c
        return b
    # states with most entries first (better packing)
    order = sorted(range(nst), key=lambda s: -len(T['act'][s]))
    for s in order:
        a = T['act'][s]
        if not a: continue
        items = []
        for t, (k, v) in sorted(a.items()):
            if k == 'S': items.append((t, v, t))
            else: items.append((t, -v, t))
        pact[s] = place(items)
    nnt = max(T['ntnum'].values()) + 1
    defgoto = [0] * nnt; pgoto = [FLAG] * nnt
    for nt in sorted(T['gotos'], key=lambda n: -len(T['gotos'][n])):
        g = T['gotos'][nt]
        cnt = collections.Counter(g.values()); dflt = cnt.most_common(1)[0][0]
        defgoto[nt] = dflt
        items = [(src, dst, src) for src, dst in g.items() if dst != dflt]
        if items: pgoto[nt] = place(items)
    last = max(table) + 1
    yytable = [0] * last; yycheck = [-1] * last
    for i, v in table.items(): yytable[i] = v; yycheck[i] = check[i]
    defact = [T['defact'][s] for s in range(nst)]
    return dict(yypact=pact, yydefact=defact, yytable=yytable, yycheck=yycheck, yypgoto=pgoto, yydefgoto=defgoto,
                yyr1=T['yyr1'], yyr2=T['yyr2'], YYLAST=last - 1, YYFINAL=final, NTBASE=ntok, nstates=nst)
if __name__ == '__main__':
    out = sys.argv[1]; ext = '--ext' in sys.argv
    os.makedirs(out, exist_ok=True)
    G2 = build(ext)
    write_y(G2, out + '/grammar.y')
    root = automaton(out + '/grammar.y', out + '/grammar.xml')
    T = tables(root, G2)
    P = pack(T)
    json.dump(P, open(out + '/tables.json', 'w'))
    print('rules', len(G2), 'states', P['nstates'], 'YYLAST', P['YYLAST'], 'YYFINAL(final state)', P['YYFINAL'], 'ntbase', P['NTBASE'])
