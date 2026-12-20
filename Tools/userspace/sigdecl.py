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
    if corpus not in _live:
        try: _live[corpus] = json.load(open(os.path.join(repo, 'Userspace', 'proof_inputs', 'evidence', 'fpr_livein_dec20', corpus + '.livein.json')))
        except OSError: _live[corpus] = {}
    return _live[corpus]
def sig_mismatch(decl, pc, live=None, name=''):
    """Void when the ledger pc cannot feed the FP arguments the stock function reads: (a) the stock FPR live-in set (fpr_livein.py) is non-empty AND the declaration has a non-pointer FP parameter AND the pc has no d/f letter at all; or (b) a *_CompExec thunk (forwards its FP registers; the live-in tool cannot see through it) whose declaration has non-pointer float/double parameters not typed f/d at the same index."""
    nfp = sum(1 for c in pc if c in 'df')
    if live and nfp == 0 and any(c in 'df' for c in decl): return True   # both independent indicators (stock FPR live-in AND a non-pointer FP declaration) say FP args are needed, the pc types none
    if name.endswith('CompExec'):
        return any((i >= len(pc) or pc[i] not in 'df') for i, c in enumerate(decl) if c in 'df')
    return False
