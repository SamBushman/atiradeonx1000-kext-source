#!/usr/bin/env python3
"""frame_to_struct.py CLASSIFY.tsv corpus=SRCDIR:LINKDIR ... [--apply] [--only FUNC,...] - re-express the frame of every function with a classified split object as ONE typed struct (#323, the #322 method).

For each caller named in the classification (frame_ptrarg_classify.py) the slots that rewrites.mirror_frame swallowed are read from the linked tree's `frame slots (real name = Ghidra name)` comment
(Ghidra's NN = distance below the caller's r1 = the stock offset).  The declarations of those slots are replaced by

    struct { <members at their stock offsets, byte padding between>  } fr __attribute__((aligned(16)));

with members named <name>Slot (the link step's unrename_locals rewrites any identifier equal to a naming-row name) and every use `name` in the body becomes `fr.nameSlot`.  The struct ends in a
tail pad of at least the longest callee reach of an address-taken member and 0x40 bytes (mirror_frame's reserve for objects whose tail the function never names).  The function then needs a
`mirror_skip` entry in its link config (the struct is not a frame variable mirror_frame can place).
Refused (reported, function untouched): overlapping slots (time-shared storage needs a union and a human), a slot of unknown type, `stack0x` uses, a name `fr` already in use.
--apply writes the corpus files; without it, prints what would change."""
import re, sys, os, glob, collections

SZ = {'undefined1': 1, 'undefined2': 2, 'undefined4': 4, 'undefined8': 8, 'undefined': 1, 'byte': 1, 'char': 1, 'uchar': 1, 'bool': 1, 'ushort': 2, 'short': 2, 'int': 4, 'uint': 4, 'long': 4,
      'ulong': 4, 'float': 4, 'double': 8, 'longlong': 8, 'ulonglong': 8, 'dword': 4, 'word': 2, 'unsigned': 4}
TY = '(?:' + '|'.join(sorted(SZ, key=len, reverse=True)) + ')'
DECL = re.compile(r'^(\s+)(unsigned char|void|' + TY + r')\s+(\**)\s*([A-Za-z_]\w*)\s*(?:\[\s*(0x[0-9a-fA-F]+|\d+)\s*\])?\s*;(.*)$')
HDR = re.compile(r'^/\* (\S+) @ 0x')


def link_slots(linkdir):
    out = {}
    for f in sorted(glob.glob(linkdir + '/part_*.c')):
        cur = None
        for l in open(f, errors='replace'):
            m = HDR.match(l)
            if m: cur = m.group(1)
            m = re.search(r'frame slots \(real name = Ghidra name\): (.*?)\s*\*/', l)
            if m and cur:
                d = {}
                for it in m.group(1).split(','):
                    mm = re.match(r'\s*(\w+) = (\w+)', it)
                    n = re.search(r'_([0-9a-fA-F]+)$', mm.group(2)) if mm else None
                    if mm and n: d[mm.group(1)] = int(n.group(1), 16)
                out[cur] = d
    return out


def transform(fn, text, slots, reach):
    """text = one function chunk; returns (new text, report) or (None, reason)"""
    lines = text.split('\n')
    try: ob = next(i for i, l in enumerate(lines) if l == '{')
    except StopIteration: return None, 'no body'
    end = ob + 1
    while end < len(lines) and lines[end].strip() != '': end += 1          # declaration block ends at the first blank line
    if re.search(r'stack0x|\bfr\b', '\n'.join(lines[ob:])): return None, 'stack0x use or name fr taken'
    sargs = sorted(set(-(0x100000000 - int(x, 16)) for x in re.findall(r'STACKARG\(0x(ffffff[0-9a-fA-F]{2})\)', '\n'.join(lines[ob:]))))
    mem = []; keep = []; sizes = {}
    for i in range(ob + 1, end):
        m = DECL.match(lines[i])
        if m and m.group(4) in slots:
            ind, ty, star, nm, cnt, rest = m.groups()
            size = 4 if star else (1 if ty == 'unsigned char' else SZ[ty])
            n = int(cnt, 0) if cnt else 1
            mem.append(dict(nm=nm, ty=ty, star=star, cnt=cnt, off=-slots[nm], size=size * n, al=size if size in (1, 2, 4, 8) else 4, line=i))
        elif m is None and not lines[i].lstrip().startswith(('/*', '*', '//', '#define')) and any(re.match(r'\s+\S.*\b%s\b' % re.escape(nm), lines[i]) for nm in slots):
            return None, 'slot declared in a form not understood: ' + lines[i].strip()
    got = {m['nm'] for m in mem}
    if got != set(slots): return None, 'slots without a simple declaration: %s' % sorted(set(slots) - got)
    mem.sort(key=lambda m: m['off'])
    for a, b in zip(mem, mem[1:]):
        if a['off'] + a['size'] > b['off']: return None, 'overlapping slots %s/%s' % (a['nm'], b['nm'])
    base = min([mem[0]['off']] + sargs); base -= base % 16                       # lowest stock address (negative), rounded DOWN to a 16 multiple relative to the entry r1 (keeps every member's alignment)
    body = []; pos = base
    for m in mem:
        if m['off'] > pos: body.append('    undefined1 pad_%x [%d];' % (pos - base, m['off'] - pos))
        if (m['off'] - base) % m['al']: return None, 'member %s misaligned at %d' % (m['nm'], m['off'] - base)
        nm = m['nm'] if m['nm'].endswith('Slot') else m['nm'] + 'Slot'
        m['new'] = nm
        body.append('    %s %s%s%s;   /* %s%s */' % (m['ty'], m['star'] + ('' if m['star'] else ''), nm, ' [%s]' % m['cnt'] if m['cnt'] else '', ('-0x%x' % -m['off']) if m['off'] < 0 else '0x%x' % m['off'], ''))
        pos = m['off'] + m['size']
    for a in sargs:                       # addresses into the frame the decompiler never named a variable for (&STACKARG(0xffffffb8)): free bytes of the same object
        if a >= pos: body.append('    undefined1 free_%x [%d];' % (pos - base, a + 32 - pos)); pos = a + 32
        elif a + 32 > pos: body.append('    undefined1 free_%x [%d];' % (pos - base, a + 32 - pos)); pos = a + 32
    tail = max(0x40, reach); tail += (-(pos - base + tail)) % 16
    body.append('    undefined1 tail_pad [%d];' % tail)
    decl = ['  /* the stock frame slots of this function as ONE object, members at their stock offsets (struct offset = stock distance below the caller r1 + %d; base %d): #323 */' % (-base, base),
            '  struct {'] + body + ['  } fr __attribute__((aligned(16)));']
    new = lines[:ob + 1]
    first = True
    drop = {m['line'] for m in mem}
    for i in range(ob + 1, end):
        if i in drop:
            if first: new += decl; first = False
            continue
        new.append(re.sub(r'(?<![\w.>])(%s)\b' % '|'.join(re.escape(m['nm']) for m in mem), lambda x: 'fr.' + next(q['new'] for q in mem if q['nm'] == x.group(1)), lines[i]) if lines[i].lstrip().startswith('#define') else lines[i])
    rest = '\n'.join(lines[end:])
    for a in sargs:
        rest = re.sub(r'&STACKARG\(0x%08x\)' % (a + 0x100000000), '((unsigned char *)&fr + %d)' % (a - base), rest)
    for m in mem:
        rest = re.sub(r'(?<![\w.>])%s\b(?!\s*\()' % re.escape(m['nm']), 'fr.' + m['new'], rest)
        if m['star']: pass
    return '\n'.join(new) + '\n' + rest, '%d members, base %d, tail %d' % (len(mem), base, tail)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]; apply = '--apply' in sys.argv
    only = None
    if '--only' in sys.argv: only = set(sys.argv[sys.argv.index('--only') + 1].split(',')); args = [a for a in args if a not in only and ',' not in a or '=' in a]
    cls = args[0]; cfg = dict(a.split('=') for a in args[1:])
    rows = collections.defaultdict(lambda: collections.defaultdict(int))
    for l in open(cls):
        p = l.rstrip('\n').split('\t')
        rows[(p[1], p[2])][p[3]] = max(rows[(p[1], p[2])][p[3]], int(p[6]))
    edits = collections.defaultdict(list); skipped = []
    LS = {}
    for (corpus, caller), locs in sorted(rows.items()):
        if only and caller not in only: continue
        src, link = cfg[corpus].split(':')
        if corpus not in LS: LS[corpus] = link_slots(link)
        slots = LS[corpus].get(caller)
        if not slots: skipped.append((corpus, caller, 'no frame slots in the linked tree')); continue
        for f in sorted(glob.glob(src + '/part_*.c')):
            t = open(f, errors='replace').read()
            m = re.search(r'(?m)^/\* %s @ 0x[0-9a-f]+ \(\d+ bytes\) \*/\n' % re.escape(caller), t)
            if not m: continue
            e = re.search(r'(?m)^/\* \S+ @ 0x[0-9a-f]+ \(\d+ bytes\) \*/\n', t[m.end():])
            chunk = t[m.start():m.end() + (e.start() if e else len(t) - m.end())]
            new, why = transform(caller, chunk, slots, max(locs.values()))
            if new is None: skipped.append((corpus, caller, why)); break
            edits[f].append((chunk, new)); print('OK  %s %s: %s' % (corpus, caller, why)); break
        else:
            skipped.append((corpus, caller, 'not found in the corpus'))
    for c, cl, why in skipped: print('SKIP %s %s: %s' % (c, cl, why))
    if apply:
        for f, es in edits.items():
            t = open(f, errors='replace').read()
            for old, new in es: t = t.replace(old, new, 1)
            open(f, 'w').write(t)
    print('functions ok %d, skipped %d' % (sum(len(v) for v in edits.values()), len(skipped)))


if __name__ == '__main__':
    main()
