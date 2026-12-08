#!/usr/bin/env python3
"""names_repair_anchors.py DIR [--write] - repair the `use` rows of DIR/names*.tsv whose anchors no longer match the corpus (apply_names.py --check errors).

The corpus text is the truth: renames were applied to it long ago and later code fixes (#210 float typing, #237 NaN-sound compares, #247/#248 conversions, ...) rewrote some of the lines the
anchors name. For every failing row this tool looks in the current function for the lines that contain the row's NEW name (the rename is already applied there) and re-anchors the row on the
one whose text (renames taken back, as apply_names matches) is most similar to the stale anchor. It never touches part_*.c. Rows it cannot re-anchor are listed (NOT changed); for
`local` rows whose old and new names are both gone are not handled here (edit by hand). --min=S: only re-anchor when the similarity is >= S (default 0.55).
Without --write only reports what it would change."""
import sys, os, re, io, glob, difflib, contextlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import apply_names as A

def unesc(p):
    return re.sub(r'\\(.)', r'\1', p)

def esc(s):
    return re.sub(r'([^A-Za-z0-9_@ ])', r'\\\1', s).replace(' ', r'\ ')

def main():
    args = sys.argv[1:]; write = '--write' in args
    only = None
    for a in args:
        if a.startswith('--only='): only = a[7:]
    mn = 0.55; stale = '--comment-stale' in args
    staleset = {}
    for a in args:
        if a.startswith('--min='): mn = float(a[6:])
    d = [a for a in args if not a.startswith('--')][0]
    A.FIELD_DIR = d
    rows = A.load_rows(d)
    funcs = A.load_funcs(d); A.FUNCBACK.clear(); A.FUNCBACK.update(A.func_roots(funcs))
    dtext = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', open(os.path.join(d, 'decls.h')).read(), flags=re.S)
    decl = set(A.IDENT.findall(dtext))
    byfn = {}
    for r in rows: byfn.setdefault(A.FUNCBACK.get(r[2], r[2]), []).append(r)
    edits = {}      # (file, lineno) -> {col: newvalue}
    report = []
    for pf in sorted(glob.glob(os.path.join(d, 'part_*.c'))):
        lines, fns = A.split_functions(open(pf).read())
        for name, s, e in fns:
            key = A.FUNCBACK.get(name, name)
            if key not in byfn: continue
            rws = byfn[key]; uses = [r for r in rws if len(r) == 10]
            buf = io.StringIO()
            L = list(lines)
            with contextlib.redirect_stdout(buf):
                A.apply_uses(L, s, e, name, uses, rws, decl)
            errs = {}
            for ln in buf.getvalue().splitlines():
                m = re.match(r'(.+?):(\d+): .*?: (anchor|end anchor) .* not found$', ln)
                if m: errs[(m.group(1), int(m.group(2)))] = m.group(3)
            body_ids = set(A.IDENT.findall(A.strip_strings('\n'.join(lines[s:e]))))
            for r in rws:       # `local` rows / `use` rows whose old AND new name no longer occur in the function: superseded by later rewrites
                if stale and r[3] not in body_ids and r[4] not in body_ids and (len(r) == 6 or (r[0], r[1]) in errs or True):
                    staleset[(r[0], r[1])] = '%s: neither %s nor %s occurs in %s any more' % (r[2], r[3], r[4], name)
            if not errs: continue
            back = {r[4]: r[3] for r in rws}
            brx = re.compile('|'.join(A.wb(k) for k in back)) if back else None
            norm = lambda l: A.funcback(brx.sub(lambda m: back[m.group(0)], l) if brx else l)
            brace = next(i for i in range(s, e) if lines[i] == '{')
            N = [norm(l) for l in lines]
            last_a = brace
            for r in uses:
                f, n, fn, old, new, tier, frm, to, first, last = r
                kind = errs.get((f, n))
                if kind and (f, n) in staleset: continue
                if not kind:
                    # keep order: remember where this row's anchor resolved
                    mm = re.match(r'(.*)@(\d+)$', frm)
                    pat, k = (mm.group(1), int(mm.group(2))) if mm else (frm, 1)
                    if not frm.startswith('#') and frm != '*':
                        hs = [i for i in range(brace + 1, e) if re.search(pat, N[i])]
                        if len(hs) >= k: last_a = hs[k - 1]
                    continue
                if only and kind != only: continue
                target = frm if kind == 'anchor' else to
                tpat = re.match(r'(.*)@(\d+)$', target); tbase = tpat.group(1) if tpat else target
                lit = unesc(tbase).lstrip('^').rstrip('$'); lit = re.sub(r'^\\s\*', '', lit).strip()
                lo = last_a if kind == 'anchor' else None
                cands = [i for i in range(brace + 1, e) if re.search(A.wb(new), A.strip_strings(lines[i])) or re.search(A.wb(old), A.strip_strings(lines[i]))]
                if kind == 'end anchor':        # the end of a segment lies after its start
                    mm2 = re.match(r'(.*)@(\d+)$', frm); p2, k2 = (mm2.group(1), int(mm2.group(2))) if mm2 else (frm, 1)
                    h2 = [i for i in range(brace + 1, e) if re.search(p2, N[i])]
                    if len(h2) >= k2: cands = [i for i in range(h2[k2 - 1] + 1, e)]    # an end anchor names a line that need not contain the variable
                best = None
                for i in cands:
                    sc = difflib.SequenceMatcher(None, lit, N[i].strip()).ratio()
                    if kind == 'anchor' and i < last_a: sc -= 0.05          # rows of one function are written in text order
                    if best is None or sc > best[0]: best = (sc, i)
                if best is None or best[0] < mn:
                    report.append((f, n, fn, kind, 'NO CANDIDATE', best and round(best[0], 2), lit[:90])); continue
                i = best[1]
                newpat = '^\\s*' + esc(N[i].strip()) + '$'
                same = [j for j in range(brace + 1, e) if re.search(newpat, N[j])]
                k = same.index(i) + 1
                if k > 1 and kind == 'anchor': newpat += '@%d' % k
                col = 6 if kind == 'anchor' else 7
                edits.setdefault((f, n), {})[col] = newpat
                if kind == 'anchor': last_a = i
                report.append((f, n, fn, kind, 'rewrite', round(best[0], 2), lit[:70] + '  ->  ' + N[i].strip()[:70]))
    for (f, n), why in sorted(staleset.items()): print('\t'.join([f, str(n), 'STALE', why]))
    if write and staleset:
        byf = {}
        for (f, n), why in staleset.items(): byf.setdefault(f, {})[n] = why
        for f, m in byf.items():
            ls = open(f).read().split('\n')
            for n, why in m.items():
                ls[n - 1] = '# STALE (#317, Dec 7 2026: ' + why + '; the row is kept for its evidence text) ' + ls[n - 1]
            open(f, 'w').write('\n'.join(ls))
    for r in report: print('\t'.join(str(x) for x in r))
    if write and edits:
        byf = {}
        for (f, n), cols in edits.items(): byf.setdefault(f, {})[n] = cols
        for f, m in byf.items():
            ls = open(f).read().split('\n')
            for n, cols in m.items():
                c = ls[n - 1].split('\t')
                for col, v in cols.items(): c[col] = v
                ls[n - 1] = '\t'.join(c)
            open(f, 'w').write('\n'.join(ls))
    print('rewrites %d, no candidate %d' % (sum(1 for r in report if r[4] == 'rewrite'), sum(1 for r in report if r[4] != 'rewrite')))

main()
