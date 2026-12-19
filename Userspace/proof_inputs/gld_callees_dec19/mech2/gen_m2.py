#!/usr/bin/env python3
"""gen_m2.py - mechanism 2 (path-directed synthesis) for unreached blocks, fork F, Dec 19.  Each spec is derived from the function's CFG (capstone dump in README), one spec per block-path.
_PPParserGetCharacter (stock 97b7d3f8): parser+0 text ptr, +4 length, +0xc pos, +0x10 line.  _PPStreamChunkGetStream (97b823f4): chunk byte 0 = kind, switch table (kinds 0,2-7,9 -> 824c0; 8 -> 82464; 10 -> 8249c; 1,11,>11 -> default 824cc = load from address 0 (null deref: a run must be CRASH-AGREE, not skipped))."""
G = [  # name, text, len, pos, line, block targeted
 ('g0_end',   '',        0, 0, 0, '97b7d408 ret1 (pos==len)'),
 ('g1_plain', 'xy',      2, 0, 0, '97b7d414..47c normal char'),
 ('g2_nlend', '\\n',     1, 0, 5, '97b7d454 newline at end -> store 0x20'),
 ('g3_nlmid', '\\nxy',   3, 0, 0, '97b7d45c sawNewline loop + 97b7d46c..478 pos-1'),
 ('g4_nl2',   '\\n\\n',  2, 0, 0, '97b7d45c then 97b7d454 (second newline at end)'),
 ('g5_pos',   'ab\\ncd', 5, 2, 9, 'start at the newline mid text'),
]
C = [  # name, kind word (byte0 = MSB), entryIndex, count/data words, target
 ('c0_k0',   0x00000000, 0, '97b824c0 group kinds 0,2-7,9'),
 ('c1_k5',   0x05000000, 0, '97b824c0 kind 5'),
 ('c2_k1',   0x01000000, 0, '97b824cc default via table (null load)'),
 ('c3_k12',  0x0c000000, 0, '97b824cc default via bgt (null load)'),
 ('c4_k8i0', 0x08000000, 0, '97b82464 kind 8 index 0 -> 824c0'),
 ('c5_k8i1', 0x08000000, 1, '97b82488 kind 8 index 1'),
 ('c6_k8i2', 0x08000000, 2, '97b824a8 kind 8 index 2 (setEntryWord1)'),
 ('c7_k10i0',0x0a000000, 0, '97b8249c kind 10 index 0 -> 824a8 idx 0'),
 ('c8_k10i1',0x0a000000, 1, '97b8249c kind 10 index 1'),
]
rows = []
for n, t, ln, pos, line, tg in G:
    f = 'fr_m2_getchar_%s.spec' % n
    open(f, 'w').write('# _PPParserGetCharacter (stock 97b7d3f8) path spec %s (fork F, Dec 19, gen_m2.py): %s\ntype M2P 0x40\n%s  set 0x4 %d\n  set 0xc %d\n  set 0x10 %d\ntype M2O 0x10\nfunc _PPParserGetCharacter\n  arg 0 ptr M2P\n  arg 1 ptr M2O\n' % (n, tg, ('  str 0x0 %s\n' % t) if t else '', ln, pos, line))
    rows.append(('_PPParserGetCharacter', '97b7d3f8', 'rz', f))
for n, k, i, tg in C:
    f = 'fr_m2_chunk_%s.spec' % n
    open(f, 'w').write('# _PPStreamChunkGetStream (stock 97b823f4) path spec %s (fork F, Dec 19, gen_m2.py): %s\ntype M2OUT 0x10\ntype M2CH 0x40\n  set 0x0 0x%x\n  set 0xc 0x40000000\n  set 0x10 0x1111\n  set 0x14 0x2222\n  set 0x18 0x3333\ntype M2CNT 0x10\nfunc _PPStreamChunkGetStream\n  arg 0 ptr M2OUT\n  arg 1 ptr M2CH\n  arg 2 pick 0x0\n  arg 3 ptr M2CNT\n  arg 4 pick 0x%x\n' % (n, tg, k, i))
    rows.append(('_PPStreamChunkGetStream', '97b823f4', 'rz', f))
with open('m2_cmds_f360.tsv', 'w') as o:
    for fn, a, m, f in rows:
        o.write("%s\t%s\t%s\t%s\tFNFUZZ_BIN=~/rung3/g181_g1/fnfuzz_stubfn_cov16 sh ~/rung3/fnf_F/solver_run.sh %s %s %s - 100\t%s\n" % (fn, a, m, fn, fn, m, f, f[:-5]))
print(len(rows), 'rows')
