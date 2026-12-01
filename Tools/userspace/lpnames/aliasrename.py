#!/usr/bin/env python3
"""aliasrename.py DIR FN-LIST-FILE [--check] : rename the unprefixed link-level alias labels `asm(".globl FUN_x"); asm(".set FUN_x, _TARGET");`
(the stock Ghidra name of a function that already has its real C name TARGET) to TARGET, the way the pre-existing aliases of stock-named
functions read (`.globl R300SchedModel__vslot15` / `.set R300SchedModel__vslot15, _R300SchedModel__vslot15`).
Only the aliases whose FUN_ label occurs in a function listed in FN-LIST-FILE (first tab column) are touched. A target whose name starts with `L`
is left alone (Darwin's assembler treats an `L...` symbol as local, which would break `.globl`), as is a target whose alias label already exists.
The alias lines are removed from the linked image (link_corpus.py), so only the per-part compile objects see the label; funcmap maps the symbol back."""
import re, sys, glob, os
d = sys.argv[1]; mine = set(l.rstrip('\n').split('\t')[0] for l in open(sys.argv[2])); check = '--check' in sys.argv
H = re.compile(r'^/\* (\S+) @ 0x[0-9a-f]+')
G = re.compile(r'^asm\("\.globl (FUN_[0-9a-f]+)"\);$'); S = re.compile(r'^asm\("\.set (FUN_[0-9a-f]+), _([A-Za-z]\w*)"\);$')
files = {f: open(f, errors='surrogateescape').read().split('\n') for f in sorted(glob.glob(os.path.join(d, 'part_*.c')))}
allglob = set(m for ls in files.values() for l in ls for m in [re.match(r'^asm\("\.globl (\w+)"\);$', l)] if m for m in [m.group(1)])
todo = {}
for f, ls in files.items():
    cur = None
    for i, l in enumerate(ls):
        m = H.match(l)
        if m: cur = m.group(1); continue
        m = S.match(l)
        if m and cur in mine: todo[m.group(1)] = (f, m.group(2))
n = 0
for lab, (f, tgt) in sorted(todo.items()):
    if tgt[0] == 'L' or tgt in allglob: print('skip', lab, tgt); continue
    ls = files[f]
    for i, l in enumerate(ls):
        if l == 'asm(".globl %s");' % lab: ls[i] = 'asm(".globl %s");' % tgt
        elif l == 'asm(".set %s, _%s");' % (lab, tgt): ls[i] = 'asm(".set %s, _%s");' % (tgt, tgt)
    allglob.add(tgt); n += 1; print(lab, '->', tgt)
if not check:
    for f, ls in files.items(): open(f, 'w', errors='surrogateescape').write('\n'.join(ls))
print(n, 'aliases', 'would be renamed' if check else 'renamed')
