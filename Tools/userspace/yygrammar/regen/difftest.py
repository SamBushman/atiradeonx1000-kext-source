#!/usr/bin/env python3 -I
"""Differential test of two bison-1.x-format table sets (the stock binary's vs a regenerated one): parse many random sentences of the grammar
(plus mutated, mostly invalid ones) with both and compare the reduction sequence and the accept/error outcome.
usage: difftest.py ORIG_TABLES.json NEW_TABLES.json [--ext] [N]"""
import sys, json, random
HERE = __import__('os').path.dirname(__import__('os').path.abspath(__file__))
sys.path.insert(0, HERE)
import gen_tables as g
FLAG = -32768
def load_orig(p):
    T = json.load(open(p))
    n = len(T['_yydefact'])
    return dict(yypact=T['_yypact'], yydefact=T['_yydefact'], yytable=T['_yytable'], yycheck=T['_yycheck'][:len(T['_yytable'])],
                yypgoto=T['_yypgoto'], yydefgoto=T['_yydefgoto'], yyr1=T['_yyr1'], yyr2=T['_yyr2'], YYLAST=len(T['_yytable']) - 1,
                YYFINAL=n - 1, NTBASE=95)
def parse(P, toks):
    """toks: list of token numbers (ends with 0). returns (outcome, reductions)"""
    nb = P['NTBASE']; st = [0]; i = 0; red = []; last = P['YYLAST']
    while True:
        s = st[-1]
        pa = P['yypact'][s]
        n = None
        if pa != FLAG:
            if i >= len(toks): return ('eof', red)
            t = toks[i]; y = pa + t
            if 0 <= y <= last and P['yycheck'][y] == t:
                n = P['yytable'][y]
                if n < 0: n = n  # reduce -n
                elif n == 0: return ('err', i, red)
                elif n == P['YYFINAL']: return ('acc', red)
                else: st.append(n); i += 1; continue
                red.append(-n); rule = -n
            else: n = None
        if n is None:
            rule = P['yydefact'][s]
            if rule == 0: return ('err', i, red)
            red.append(rule)
        ln = P['yyr2'][rule]
        if ln: del st[-ln:]
        nt = P['yyr1'][rule]
        s = st[-1]
        y = P['yypgoto'][nt - nb] + s if P['yypgoto'][nt - nb] != FLAG else -1
        if 0 <= y <= last and P['yycheck'][y] == s: st.append(P['yytable'][y])
        else: st.append(P['yydefgoto'][nt - nb])
def adapt_new(P):
    nb = P['NTBASE']
    P = dict(P); P['yypgoto'] = P['yypgoto'][nb:]; P['yydefgoto'] = P['yydefgoto'][nb:]
    return P
def gen_sentence(G2, rnd, depth_limit=14):
    rules = {}
    for l, rhs in G2: rules.setdefault(g.mk(l), []).append([g.mk(x) for x in rhs])
    tokset = set(g.TOK); tokidx = {t: i for i, t in enumerate(g.TOK)}
    # min derivation sizes to terminate
    INF = 10**9; size = {t: 1 for t in tokset}
    for _ in range(60):
        for l, alts in rules.items():
            for a in alts:
                s = 1 + sum(size.get(x, INF) for x in a)
                if s < size.get(l, INF): size[l] = s
    out = []
    def exp(sym, d):
        if sym in tokset: out.append(tokidx[sym]); return
        alts = rules[sym]
        if d > depth_limit: alts = [min(alts, key=lambda a: sum(size.get(x, INF) for x in a))]
        a = rnd.choice(alts)
        for x in a: exp(x, d + 1)
    exp('translation_unit', 0)
    return out + [0]
if __name__ == '__main__':
    orig = load_orig(sys.argv[1]); new = adapt_new(json.load(open(sys.argv[2])))
    ext = '--ext' in sys.argv; nums = [a for a in sys.argv[3:] if a.isdigit()]; N = int(nums[0]) if nums else 3000
    G2 = g.build(False)
    rnd = random.Random(7); bad = 0; acc = 0; errs = 0
    for k in range(N):
        s = gen_sentence(G2, rnd)
        variants = [s]
        for _ in range(3):
            m = list(s); j = rnd.randrange(len(m))
            op = rnd.choice('dir')
            if op == 'd': del m[j]
            elif op == 'i': m.insert(j, rnd.randrange(3, 95))
            else: m[j] = rnd.randrange(3, 95)
            variants.append(m + [0] if m[-1] != 0 else m)
        for v in variants:
            a = parse(orig, v + ([0] if v[-1] == 0 else [])); b = parse(new, v)
            if a[0] == 'acc': acc += 1
            if a[0] == 'err': errs += 1
            if a[0] == 'eof' or a[0] != b[0] or a[-1] != b[-1] or (a[0] == 'err' and a[1] != b[1]):
                bad += 1
                if bad < 5: print('MISMATCH', v[:30], a[0], b[0], a[1] if a[0]=='err' else '', b[1] if b[0]=='err' else '', len(a[-1]), len(b[-1]))
    print('sentences', N * 4, 'accepted', acc, 'errors', errs, 'mismatches', bad)
