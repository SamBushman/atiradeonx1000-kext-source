#!/usr/bin/env python3
"""frame_view_audit.py STOCKREACH.tsv corpus=SRCDIR ... - #323 criterion 2 check, one line per audit site: after the re-expression the address taken is a VIEW of the function's single `fr` frame object
(`#define NAME (*((T *)((char *)&fr + K)))` / `((T *)((char *)&fr + K))`), and the stock callee reach R (Userspace/ptrarg_stockreach_dec10.tsv, from the STOCK disassembly) fits in the object:
K + R <= sizeof(fr) (host gcc -m32 -malign-double = the PPC struct rules).  OK / NOT-A-VIEW / TOO-SMALL per site; exit 1 if any site is not OK."""
import re, sys, glob, subprocess, tempfile, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from frame_struct_offsets_check import PRE

def fsize(body):
    c = PRE + 'struct S {\n%s\n};\n#include <stdio.h>\nint main(void){printf("%%d",(int)sizeof(struct S));return 0;}\n' % body
    d = tempfile.mkdtemp(); open(d + '/a.c', 'w').write(c)
    if subprocess.run(['gcc', '-m32', '-malign-double', '-w', d + '/a.c', '-o', d + '/a'], capture_output=True).returncode: return None
    return int(subprocess.run([d + '/a'], capture_output=True, text=True).stdout)

cfg = dict(a.split('=') for a in sys.argv[2:])
chunks = {}
for corpus, src in cfg.items():
    for f in sorted(glob.glob(src + '/part_*.c')):
        t = open(f, errors='replace').read()
        ms = list(re.finditer(r'(?m)^/\* (\S+) @ 0x[0-9a-f]+ \(\d+ bytes\) \*/\n', t))
        for i, m in enumerate(ms): chunks[(corpus, m.group(1))] = t[m.start():ms[i + 1].start() if i + 1 < len(ms) else len(t)]
tot = bad = 0
for l in open(sys.argv[1]):
    p = l.rstrip('\n').split('\t')
    if p[0] != 'STOCKREACH': continue
    corpus, caller, local, reach = p[1], p[2], p[3], int(p[8])
    ch = chunks.get((corpus, caller)) or next((v for (c_, n_), v in chunks.items() if n_ == caller), None); tot += 1   # the tsv's corpus column names the callee's corpus for imports
    if ch is None: print('NOT-FOUND', corpus, caller, local); bad += 1; continue
    s = re.search(r'\n\s*struct \{\n(.*?)\n\s*\} fr __attribute__', ch, re.S)
    m = re.search(r'#define %s \(?\(?\*?\(?\(([^()]+?) \*\)\(\(char \*\)&fr \+ (\d+)\)\)' % re.escape(local), ch) or re.search(r'#define %s .*&fr \+ (\d+)\)' % re.escape(local), ch)
    if not s or not m: print('NOT-A-VIEW', corpus, caller, local); bad += 1; continue
    K = int(m.group(m.lastindex)); size = fsize(s.group(1))
    if size is None: print('COMPILE-FAIL', corpus, caller); bad += 1; continue
    if K + reach > size: print('TOO-SMALL', corpus, caller, local, 'K', K, 'reach', reach, 'sizeof', size); bad += 1
    else: print('OK', corpus, caller, local, '%s->%s' % (p[5], p[6]), 'view at +%d, stock reach %d, object %d bytes' % (K, reach, size))
print('sites %d, problems %d' % (tot, bad)); sys.exit(1 if bad else 0)
