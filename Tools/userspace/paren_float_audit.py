#!/usr/bin/env python3
"""paren_float_audit.py FLATDIR PARENDIR CORPUS_PPC_DIR [--verbose] - class #26 (float association, #241) audit: does the corpus keep every right-nested float chain that the
DECOMP_PAREN_FLOAT=1 dump keeps?

FLATDIR / PARENDIR are two Tools/userspace/gs/DecompAll.java outputs of the SAME Ghidra project (one function per 0x<addr>.txt), made without / with DECOMP_PAREN_FLOAT=1.
For every function whose two dumps differ (the dumps differ only by parentheses) the arithmetic CHAINS (apply_paren_float.py: operands joined by + - * /, key = operand count +
operator string) are counted in the flat dump, the paren dump and the corpus function (found by its `/* name @ 0x<addr> (` header in CORPUS_PPC_DIR/part_*.c).
  NEW  = chains of the paren dump not in the flat dump (the nested groups and the shorter outer chains they leave);  GONE = chains of the flat dump not in the paren dump.
A function PASSES when the corpus has at least as many chains of every NEW key as the paren dump AND no more chains of a GONE key than the paren dump has (so the flat
chain is not still there).  Anything else is printed as LEFT with the keys, to be read by hand (the corpus has renames, split statements and hand edits, so a mismatch is a
lead, not a verdict).  Names/hand fixes are not needed for the count: only the shape of the arithmetic is compared.
Output: one `PASS|LEFT|NOCORPUS addr name ...` line per differing function and a `TOTAL differing N pass P left L nocorpus C` line."""
import re, sys, os, glob, collections

HERE = os.path.dirname(os.path.abspath(__file__))
src = open(os.path.join(HERE, 'apply_paren_float.py')).read()
src = src[:src.rindex('main()')]          # the helpers only (the tool's own main() call is the last line)
exec(compile(src, 'apply_paren_float_helpers', 'exec'))


def chain_keys(text):
    cs = strip_comments(text)
    C = Chains(tokenize(cs))
    return collections.Counter(key(c) for c in C.chains if len(c[0]) >= 2)


def body_of(dump):
    # drop the "// Function:" header lines
    return '\n'.join(l for l in dump.split('\n') if not l.startswith('// '))


def corpus_functions(ppc):
    out = {}
    for f in sorted(glob.glob(os.path.join(ppc, 'part_*.c'))):
        lines = open(f, errors='replace').read().split('\n')
        starts = [(i, re.match(r'/\* (\S+) @ 0x([0-9a-fA-F]+) \(', l)) for i, l in enumerate(lines)]
        starts = [(i, m) for i, m in starts if m] + [(len(lines), None)]
        for k in range(len(starts) - 1):
            i, m = starts[k]
            out[m.group(2).lower().lstrip('0') or '0'] = (m.group(1), '\n'.join(lines[i + 1:starts[k + 1][0]]))
    return out


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    verbose = '--verbose' in sys.argv
    flatd, pard, ppc = args[:3]
    corp = corpus_functions(ppc)
    npass = nleft = nnc = ndiff = 0
    for pf in sorted(glob.glob(os.path.join(pard, '0x*.txt'))):
        base = os.path.basename(pf)
        ff = os.path.join(flatd, base)
        if not os.path.exists(ff): continue
        p = body_of(open(pf, errors='replace').read()); f = body_of(open(ff, errors='replace').read())
        if p == f: continue
        ndiff += 1
        addr = base[2:-4].lower().lstrip('0') or '0'
        if addr not in corp:
            print('NOCORPUS %s' % addr); nnc += 1; continue
        name, cbody = corp[addr]
        kp = chain_keys(p); kf = chain_keys(f); kc = chain_keys(cbody)
        new = kp - kf; gone = kf - kp
        bad = []
        for k in new:
            if kc[k] < kp[k]: bad.append('missing %s corpus %d < dump %d' % (k, kc[k], kp[k]))
        for k in gone:
            if kc[k] > kp[k]: bad.append('flat-chain-still %s corpus %d > dump %d' % (k, kc[k], kp[k]))
        if bad:
            nleft += 1; print('LEFT %s %s: %s' % (addr, name, '; '.join(bad)))
        else:
            npass += 1
            if verbose: print('PASS %s %s (new %d keys)' % (addr, name, len(new)))
    print('TOTAL differing %d pass %d left %d nocorpus %d' % (ndiff, npass, nleft, nnc))
    return 1 if nleft or nnc else 0


sys.exit(main())
