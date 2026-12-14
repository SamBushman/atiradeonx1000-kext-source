#!/usr/bin/env python3
"""fwd_params_scan.py CORPUS_DIR : functions of the corpus that carry a parameter named like a forwarded/stale register (fwd*, passThrough*, forwarded*, stale*).
Such a parameter is declared because the stock function passes that incoming register on (to a callee or a tail call) without using it, so a COVERAGE=1
(-finstrument-functions) build loses it across the entry-hook call (it clobbers the volatile r5..r10 / f1..f13): link_corpus.py marks these no_instrument_function.
Prints `name<TAB>params`; the count goes to stderr."""
import sys, re, glob, os
PAT = re.compile(r'^(fwd\w*|passThrough\w*|forwarded\w*|stale\w*|\w*Shadow\w*)$')
HDR = re.compile(r'(?m)^/\* (\S+) @ 0x[0-9a-f]+ \(\d+ bytes\) \*/\n([^\n]*\()([^\n]*)\)?[^\n]*\n')
def scan(text):
    out = []
    for m in HDR.finditer(text):
        end = text.find('\n{', m.end() - 1)
        sig = text[m.start(2):end if end > 0 else m.end()]
        # parameter names: identifiers inside the parentheses and in the K&R declaration lines
        names = set(re.findall(r'[A-Za-z_]\w*', sig))
        hit = sorted(n for n in names if PAT.match(n))
        if hit: out.append((m.group(1), hit))
    return out
if __name__ == '__main__':
    n = 0
    for f in sorted(glob.glob(os.path.join(sys.argv[1], 'part_*.c')) + glob.glob(os.path.join(sys.argv[1], 'unowned_code', 'part_*.c'))):
        for name, hit in scan(open(f, errors='replace').read()):
            n += 1; print('%s\t%s\t%s' % (name, ','.join(hit), os.path.basename(f)))
    print('%d functions' % n, file=sys.stderr)
