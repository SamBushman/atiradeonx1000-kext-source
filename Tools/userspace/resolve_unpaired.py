#!/usr/bin/env python3
"""resolve_unpaired.py - pair stock ledger rows that have no head symbol of the same name (callflow UNPAIRED), fork F, Dec 19 (coordinator: head pairing by symbol AND by mangled-name aliasing, then byte/sig match as G did for laneBytes).
Tier 1 (alias): the ledger name is the flattened demangled name (`::`->`__`, punctuation -> `_`); a head mangled symbol matches when its c++filt text, reduced to alphanumerics (std::basic_string<char,...> folded to std::string, parameter list optional), equals / prefixes the ledger name's alphanumerics, uniquely.
Tier 2 (sig): the stock function's normalised instruction signature (mnemonics without nop, register operands dropped, immediates < 0x10000 kept, branch/call targets dropped) against every head function of the corpus whose size is within 0.67x..1.5x: difflib ratio >= 0.88 and a unique best (>= 0.04 above the runner-up), and the call-callee NAME sequence must agree when both sides have named callees.
Output TSV: corpus,name,tier,head_symbol,ratio,second.   Unmatched rows are listed as NONE."""
import sys, os, re, subprocess, collections, difflib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import callflow as cf
def key(s):
    s = re.sub(r'std::basic_string<char, std::char_traits<char>, std::allocator<char> >', 'std::string', s)
    s = re.sub(r'std::basic_string<char, std::char_traits<char>, pool_allocator<char> >', 'std::string', s)
    s = s.replace('std::_Select1st', 'std::_Select1st')
    return re.sub(r'[^A-Za-z0-9]', '', s).lower()
def sig(img, a, size):
    """tokens: mnemonic; for ops with a small immediate (|v| < 0x10000, not a branch) the immediate; for bl/b to a named function the callee name (canon, _hash suffix stripped)."""
    ins = cf.decode(img, a, a + size); out = []
    for x in sorted(ins):
        i = ins[x]; m = i.m
        if m == 'nop': continue
        if m in ('bl', 'b', 'bla') and i.ops:
            t = cf.num(i.ops[0]); n = img.addr2name.get(t) if t is not None else None
            if n: out.append('call:' + re.sub(r'_(?:[0-9a-f]{5,8})$', '', cf.canon(n))); continue
            out.append(m); continue
        imm = [str(v) for v in (cf.num(o) for o in i.ops[1:]) if v is not None and abs(v) < 0x10000 and not m.startswith('b')]
        out.append(m + (':' + ','.join(imm) if imm else ''))
    return out
def main():
    corp = sys.argv[1]; unp = [l.rstrip('\n').split('\t')[1] for l in open(sys.argv[2]) if l.split('\t')[0] == corp and l.rstrip('\n').split('\t')[2] == 'UNPAIRED']
    sf, hf = cf.CORP[corp]
    rows = {r[1]: r for r in (l.rstrip('\n').split('\t') for l in open(cf.LEDGER)) if r[0] == corp}
    S = cf.Img(cf.IMG + sf, True); H = cf.Img(cf.IMG + hf, False)
    ms = [n for n in H.fsyms if n.lstrip('_').startswith('Z')]
    dem = subprocess.run(['c++filt'], input='\n'.join(n[1:] if n.startswith('__Z') else n for n in ms), capture_output=True, text=True).stdout.split('\n')
    km = collections.defaultdict(list)
    for n, d in zip(ms, dem): km[key(d)].append(n); km[key(re.sub(r'\(.*$', '', d))].append(n)
    hs = sorted(H.fsyms.items(), key=lambda x: x[1]); hsz = {}
    for i, (n, a) in enumerate(hs): hsz[n] = (a, (hs[i + 1][1] if i + 1 < len(hs) else a + 0x400) - a)
    hsig = {}
    out = []
    for nm in unp:
        r = rows.get(nm)
        k = key(nm); hit = set(km.get(k, []))
        if not hit and len(k) > 8:
            hit = {v for kk, vs in km.items() if kk == k or kk.startswith(k) for v in vs}
        if len(hit) == 1: out.append((corp, nm, 'alias', next(iter(hit)), '', '')); continue
        if r is None: out.append((corp, nm, 'NONE', '', '', '')); continue
        sa = int(r[2], 16); size = int(r[3]); ss = sig(S, sa, size)
        sc = []
        for n, (a, sz) in hsz.items():
            if not (size * 0.67 <= sz <= size * 1.5): continue
            if n not in hsig:
                try: hsig[n] = sig(H, a, sz)
                except Exception: hsig[n] = []
            if not hsig[n]: continue
            sc.append((difflib.SequenceMatcher(None, ss, hsig[n], autojunk=False).ratio(), n))
        sc.sort(reverse=True)
        tie = [n for r_, n in sc if r_ == sc[0][0]] if sc else []
        if len(tie) > 1 and sc[0][0] >= 0.88: out.append((corp, nm, 'AMBIGUOUS', ';'.join(tie[:6]), '%.3f' % sc[0][0], '%d identical' % len(tie))); continue
        if sc and sc[0][0] >= 0.88 and (len(sc) == 1 or sc[0][0] - sc[1][0] >= 0.04): out.append((corp, nm, 'sig', sc[0][1], '%.3f' % sc[0][0], '%.3f' % (sc[1][0] if len(sc) > 1 else 0)))
        else: out.append((corp, nm, 'NONE', sc[0][1] if sc else '', '%.3f' % sc[0][0] if sc else '', '%.3f' % sc[1][0] if len(sc) > 1 else ''))
    for o in out: print('\t'.join(o))
if __name__ == '__main__': main()
