#!/usr/bin/env python3
"""sigdecl.py - corpus declaration signatures for the ingest gate (fork H, coordinator Dec 20).
decl_sigs(repo, corpus) -> {function: pc-string}: one letter per declared parameter: d = double, f = float, p = pointer, i = other. Ghidra's 'forwarded*Arg' filler params are ignored.
sig_mismatch(decl, pc) -> True when a declared float/double parameter is not f/d at the same index in the ledger pc (the harness would feed integer words where the function reads FP registers)."""
import re, os, glob
DIRS = {'GLEngine': 'GLEngine', 'GLDriver': 'ATIRadeonX1000GLDriver', 'libGLProgrammability': 'libGLProgrammability', 'VA': 'ATIRadeonX1000VADriver', 'GA': 'ATIRadeonX1000GA', 'libGL': 'libGL'}
_cache = {}
def _letter(ty):
    if '*' in ty: return 'p'
    if re.search(r'\bdouble\b', ty): return 'd'
    if re.search(r'\bfloat\b', ty): return 'f'
    return 'i'
def decl_sigs(repo, corpus):
    if corpus in _cache: return _cache[corpus]
    res = {}
    d = os.path.join(repo, 'Userspace', DIRS.get(corpus, corpus), 'ppc')
    for f in sorted(glob.glob(os.path.join(d, 'part_*.c'))):
        t = open(f, errors='replace').read()
        # modern: <ret> name(<typed params>)\n{    K&R: <ret> name(a, b, c)\n  type a;\n  type b;\n{
        for m in re.finditer(r'^[A-Za-z_][\w \*]*?[ \*](\w+)\(([^)]*)\)[ \t]*\n((?:[ \t]+[^\n;{}]+;[ \t]*\n)*)\{', t, re.M):
            n, args, kr = m.group(1), m.group(2), m.group(3)
            if n in res: continue
            ps = [a.strip() for a in args.split(',') if a.strip() and a.strip() != 'void']
            ps = [a for a in ps if not re.search(r'forwarded\w*Arg', a)]
            s = ''
            if kr.strip():
                types = {}
                for ln in kr.split('\n'):
                    mm = re.match(r'\s*(.*?)(\w+)\s*;\s*$', ln)
                    if mm: types[mm.group(2)] = mm.group(1) + ('*' if '[' in ln else '')
                for a in ps: s += _letter(types.get(a, 'int'))
            else:
                for a in ps:
                    ty = re.sub(r'\b\w+$', '', a).strip() if ' ' in a else a
                    s += _letter(ty)
            res[n] = s
    _cache[corpus] = res
    return res
import json
_live = {}
def livein(repo, corpus):
    """v2 (G commit 96a9c9e7): {name: {live, unknown}}; the gate uses `live` only (unknown is ignored once live is non-empty)."""
    if corpus not in _live:
        try: _live[corpus] = json.load(open(os.path.join(repo, 'Userspace', 'proof_inputs', 'evidence', 'fpr_livein_dec20', corpus + '.livein_v2.json')))
        except OSError: _live[corpus] = {}
    return _live[corpus]
def sig_mismatch(decl, pc, live=None, name=''):
    """One-indicator gate (coordinator/G Dec 20): void a run row when the stock function's v2 live FPR set is non-empty AND the ledger pc has no d or f letter."""
    lv = live.get('live') if isinstance(live, dict) else live
    return bool(lv) and not any(c in 'df' for c in pc)
