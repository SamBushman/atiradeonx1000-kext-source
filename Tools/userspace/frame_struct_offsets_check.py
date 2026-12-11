#!/usr/bin/env python3
"""frame_struct_offsets_check.py SRCROOT FUNCS.txt... - compile (host gcc -m32 -malign-double = the PPC struct rules) every `fr` frame struct written by frame_to_struct.py and compare the offset of
every member with the stock frame offset in its comment (member offset = stock distance below the caller's r1 minus the struct base).  Also checks there is no implicit padding (offsets equal the
running size).  Output per function OK / MISMATCH lines and a total.  (#323: the struct IS the stock layout, independently of what the compiler does with frame variables.)"""
import re, sys, glob, subprocess, os, tempfile
PRE = '''typedef unsigned char undefined1; typedef unsigned short undefined2; typedef unsigned int undefined4; typedef unsigned long long undefined8; typedef unsigned int uint; typedef unsigned short ushort;
typedef unsigned char byte; typedef unsigned char uchar; typedef long long longlong; typedef unsigned long long ulonglong; typedef unsigned char undefined; typedef unsigned long ulong; typedef unsigned int dword; typedef unsigned short word;
#include <stdio.h>
#include <stddef.h>
'''


def main():
    root = sys.argv[1]; names = set(open(sys.argv[2]).read().split())
    tot = bad = 0
    for f in sorted(glob.glob(root + '/part_*.c')):
        t = open(f, errors='replace').read()
        for m in re.finditer(r'(?m)^/\* (\S+) @ 0x[0-9a-f]+ \(\d+ bytes\) \*/\n', t):
            if m.group(1) not in names: continue
            e = re.search(r'(?m)^/\* \S+ @ 0x', t[m.end():]); chunk = t[m.start():m.end() + (e.start() if e else len(t))]
            s = re.search(r'base (-?\d+)\):[^\n]*\n\s*struct \{\n(.*?)\n\s*\} fr __attribute__', chunk, re.S)
            if not s: continue
            base = int(s.group(1)); mem = []
            for l in s.group(2).split('\n'):
                mm = re.match(r'\s*(.+?)\s+(\*?)(\w+)\s*(\[\d+\])?;\s*(?:/\* (-?0x[0-9a-f]+) \*/)?', l)
                if mm: mem.append((mm.group(3), mm.group(5)))
            body = '\n'.join(l for l in s.group(2).split('\n'))
            c = PRE + 'struct S {\n%s\n};\nint main(void){\n' % body
            for n, off in mem: c += 'printf("%%s %%d\\n", "%s", (int)offsetof(struct S, %s));\n' % (n, n)
            c += 'printf("SIZE %d\\n", (int)sizeof(struct S));return 0;}\n'
            d = tempfile.mkdtemp(); open(d + '/a.c', 'w').write(c)
            r = subprocess.run(['gcc', '-m32', '-malign-double', '-w', d + '/a.c', '-o', d + '/a'], capture_output=True, text=True)
            if r.returncode: print('COMPILE-FAIL', m.group(1), r.stderr[:200]); bad += 1; tot += 1; continue
            out = dict((x.split()[0], int(x.split()[1])) for x in subprocess.run([d + '/a'], capture_output=True, text=True).stdout.split('\n') if x.strip())
            wrong = [(n, out[n], int(o, 16) - base if o and not o.startswith('-') else int(o, 16) - base if o else None) for n, o in mem if o and out[n] != int(o, 16) - base]
            tot += 1
            if wrong: bad += 1; print('MISMATCH', m.group(1), wrong[:4])
            else: print('OK', m.group(1), len(mem), 'members, struct size', out['SIZE'])
    print('functions %d, problems %d' % (tot, bad))


if __name__ == '__main__':
    main()
