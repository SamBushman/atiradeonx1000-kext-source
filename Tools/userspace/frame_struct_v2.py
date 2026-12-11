#!/usr/bin/env python3
"""frame_struct_v2.py CORPUS_DIR NAMES.txt BASELINE_LINK_DIR [--apply] - make the #323 `fr` frame structs codegen-equivalent to the link step's `ghidra_frame[N]` array.

frame_to_struct.py (v1) declared the frame as a struct aligned(16) and accessed members by name. gcc then compiles typed member access differently from the baseline's
`*(T *)((char *)ghidra_frame + K)` (alias analysis: 3-4 instructions fewer/more, other registers), and the 16-alignment moves the object. v2 keeps the struct as the ONE typed frame object
(layout documentation + the audit's single object) but
  * aligns it like the baseline array (8) and starts it at the baseline's base (stock lowest offset rounded down to 8, not 16),
  * sizes it like the baseline array (N*8 bytes, read from the baseline linked tree),
  * accesses the slots exactly as rewrites.mirror_frame does: `(*(T *)((char *)&fr + K))`, arrays and `&slot` as `((T *)((char *)&fr + K))`."""
import re, sys, os, glob
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rewrites import ctype_of, SIGNED
from frame_to_struct import SZ

MEM = re.compile(r'^(\s+)(unsigned char|void|[A-Za-z_][\w ]*?)\s+(\**)\s*(\w+)\s*(?:\[\s*(0x[0-9a-fA-F]+|\d+)\s*\])?;\s*(?:/\* (-?0x[0-9a-f]+) \*/)?\s*$')

def baseline_nq(link_dir):
    d = {}
    for f in glob.glob(os.path.join(link_dir, 'part_*.c')):
        cur = None
        for l in open(f, errors='replace'):
            m = re.match(r'/\* \S+ @ (0x[0-9a-f]+)', l)
            if m: cur = m.group(1)
            m = re.search(r'unsigned long long ghidra_frame\[(\d+)\]', l)
            if m and cur: d[cur] = int(m.group(1))
    return d

def cast_for(m, K):
    ty = m['ty'] + (' ' + '*' * len(m['star']) if m['star'] else '')
    t = ty if (m['star'] or ty in SIGNED or ty in ('unsigned char', 'signed char', 'unsigned int', 'unsigned short', 'long long', 'unsigned long long', 'bool')) else ctype_of(ty)
    return t, K

def convert(name, chunk, nq):
    lines = chunk.split('\n')
    try:
        s0 = next(i for i, l in enumerate(lines) if l == '  struct {' and 'ONE object' in lines[i - 1])
        s1 = next(i for i in range(s0, len(lines)) if lines[i].startswith('  } fr __attribute__'))
    except StopIteration:
        return None, 'no v1 struct'
    hm = re.search(r'base (-?\d+)\)', lines[s0 - 1]); base_old = int(hm.group(1))
    mem = []; other = []; pos = 0      # pos: relative offset within the OLD struct
    for l in lines[s0 + 1:s1]:
        m = MEM.match(l)
        if not m: return None, 'struct line not understood: ' + l
        ind, ty, star, nm, cnt, off = m.groups()
        size = 4 if star else SZ.get(ty, 1 if ty == 'unsigned char' else None)
        if size is None: return None, 'type size unknown: ' + ty
        n = int(cnt, 0) if cnt else 1
        if nm.endswith('Slot') or off:
            mem.append(dict(nm=nm, ty=ty, star=star, cnt=cnt, rel=pos, size=size * n, off=off))
        other.append((nm, pos, size * n)); pos += size * n
    # new base: stock lowest address rounded down to 8 (the baseline array starts there)
    low = base_old + 0   # old base is the lowest address rounded to 16: the lowest stock address is the first named member or free area
    ks = [int(x) for x in re.findall(r'\(\(unsigned char \*\)&fr \+ (\d+)\)', chunk)]
    lowest = base_old + min([m['rel'] for m in mem] + ks)
    base_new = lowest - (lowest % 8)
    d = base_old - base_new
    lead = None
    if d < 0:
        # the v1 struct starts with a pad: shorten it
        for i in range(s0 + 1, s1):
            mp = re.match(r'(\s+undefined1 pad_0 )\[(\d+)\];', lines[i])
            if mp and int(mp.group(2)) >= -d: lead = (i, int(mp.group(2)) + d); break
        if lead is None: return None, 'new base above old base and no leading pad'
    # total size must equal the baseline array
    named_end = max(m['rel'] + m['size'] for m in mem)
    free = [(nm, p, sz) for nm, p, sz in other if nm.startswith('free_')]
    body_end = max([named_end] + [p + sz for _, p, sz in free])
    total = nq * 8
    tail = total - (body_end + d)
    if tail < 0: return None, 'baseline array (%d) smaller than the members (%d)' % (total, body_end + d)
    out = lines[:s0 - 1]
    out.append('  /* the stock frame of this function as ONE object (#323): layout = the stock frame slots at their stock offsets (struct offset = stock distance below the caller r1 + %d), size and alignment as the link step\'s ghidra_frame array; slots are accessed as (*(T *)((char *)&fr + K)) exactly as rewrites.mirror_frame writes them */' % (-base_new))
    out.append('  struct {')
    if d > 0: out.append('    undefined1 head_pad [%d];' % d)
    for i, l in zip(range(s0 + 1, s1), lines[s0 + 1:s1]):
        if re.match(r'\s+undefined1 tail_pad', l): continue
        if lead and i == lead[0]:
            if lead[1] > 0: out.append('    undefined1 pad_0 [%d];' % lead[1])
            continue
        out.append(l)
    out.append('    undefined1 tail_pad [%d];' % tail)
    out.append('  } fr __attribute__((aligned(8)));')
    rest = '\n'.join(lines[s1 + 1:])
    # decl block lines before the struct (#define lines) and the body use fr.NAME
    pre = '\n'.join(out[:s0 - 1]); head = '\n'.join(out[s0 - 1:])
    def expr(m, addr=False):
        t, K = cast_for(m, m['rel'] + d)
        p = '((%s *)((char *)&fr + %d))' % (t, K)
        return p if (addr or m['cnt']) else '(*%s)' % p
    for body_name in ('rest', 'pre'):
        txt = rest if body_name == 'rest' else pre
        for m in mem:
            n = m['nm']
            # unary & only: `a & fr.b` / `a && fr.b` keep their operator and use the slot as a value
            txt = re.sub(r'([\w\)\]&]\s*)?(&\s*\(\s*fr\.%s\s*\)|&\s*fr\.%s\b%s)' % (re.escape(n), re.escape(n), r'(?!\s*\[)' if m['cnt'] else ''), lambda _m, m=m: (_m.group(1) + _m.group(2)[0] + ' ' + expr(m)) if _m.group(1) else expr(m, True), txt)
            if m['size'] == 2 and not m['cnt']:
                txt = re.sub(r'(?m)^(\s*)fr\.%s = (CONCAT22\()' % re.escape(n), lambda _m, m=m: '%s(*(unsigned int *)((char *)&fr + %d)) = %s' % (_m.group(1), m['rel'] + d, _m.group(2)), txt)
            txt = re.sub(r'\bfr\.%s\b' % re.escape(n), lambda _m, m=m: expr(m), txt)
        txt = re.sub(r'\(\(unsigned char \*\)&fr \+ (\d+)\)', lambda _m: '((unsigned char *)&fr + %d)' % (int(_m.group(1)) + d), txt)
        if body_name == 'rest': rest = txt
        else: pre = txt
    if re.search(r'\bfr\.', pre + rest): return None, 'fr. use left: ' + re.search(r'.{40}\bfr\.\w+', pre + rest).group(0)
    return pre + '\n' + head + '\n' + rest, 'd=%d tail=%d nq=%d' % (d, tail, nq)

def main():
    corpus, names, bdir = sys.argv[1:4]; apply = '--apply' in sys.argv
    nq = baseline_nq(bdir)
    want = [l.strip() for l in open(names) if l.strip()]
    done = 0; fail = []
    for f in sorted(glob.glob(os.path.join(corpus, 'part_*.c'))):
        txt = open(f, errors='surrogateescape').read(); new = txt
        for n in want:
            for key in (n, '_' + n):
                m = re.search(r'(?m)^/\* %s @ 0x' % re.escape(key), new)
                if m: break
            else: continue
            i = m.start(); mm = re.search(r'\n/\* \S+ @ 0x', new[i + 10:]); j = i + 10 + mm.start() if mm else len(new)
            chunk = new[i:j]
            if 'ONE object' not in chunk: continue
            q = nq.get(re.match(r'/\* \S+ @ (0x[0-9a-f]+)', chunk).group(1))
            if q is None: fail.append((n, 'no baseline ghidra_frame')); continue
            r, why = convert(n, chunk, q)
            if r is None: fail.append((n, why)); continue
            new = new[:i] + r + new[j:]; done += 1; print('ok  ', n, why)
        if apply and new != txt: open(f, 'w', errors='surrogateescape').write(new)
    for n, w in fail: print('FAIL', n, w)
    print('converted', done, 'failed', len(fail), 'of', len(want))
main()
