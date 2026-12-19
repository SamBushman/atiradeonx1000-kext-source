#!/usr/bin/env python3
"""image_stream_diff.py IMG_A IMG_B OUT.tsv  - per-function instruction-stream comparison of two rebuilt images (same corpus, different source revision).
Functions = text symbols (name-matched).  Stream normalisation: bl/b targets outside the function -> callee SYMBOL name; in-function branches -> relative instruction offset; a data address built by `lis rX,hi` + a load/store/addi
displacement is evaluated and replaced by the SYMBOL (+offset) it lands on in that image (nearest symbol at or below it in the same section, else section+offset): two images compare equal only if the
same symbol+offset is addressed, not whenever 'some displacement' differs; everything else (registers, stack offsets, frame size) is kept as is.
Result per function: SAME, SIZE (instruction count differs), FRAME (the stwu frame size differs), STREAM (same length, instructions differ), ONLY-A / ONLY-B.  For STREAM/SIZE the first differing
instruction pair and the number of differing instructions are given, so the cause (dropped FPR param: fewer stfd/lfd/fmr; changed callee argument setup) can be read."""
import sys, os, re, collections, difflib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil
from capstone import Cs, CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN
md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
# SKIPDATA: capstone stops at the first undecodable word, and PPC gcc puts jump tables INLINE after the bctr, so without this every function with a switch was compared only up to its table (fixed Dec 19: earlier SAME verdicts for such functions were unsound)
md.skipdata = True
md.skipdata_setup = ('.long', None, None)
def load(p):
    m = machoutil.load(p); t = [s for s in m.secs if s['name'] == '__text'][0]
    syms = sorted((s['value'], s['name']) for s in m.syms if s['sect'] and t['addr'] <= s['value'] < t['addr'] + t['size'] and not s['name'].startswith('lbl_') and (s['type'] & 0xe) == 0xe)
    byaddr = {}
    for a, n in syms: byaddr.setdefault(a, n)
    ends = sorted(byaddr) + [t['addr'] + t['size']]
    fns = {}
    for i, a in enumerate(sorted(byaddr)):
        fns.setdefault(byaddr[a], (a, ends[i + 1]))
    return m, byaddr, fns
def datamap(m):
    """data symbols + sections of an image: addr -> 'symbol+off' (nearest symbol at or below the address inside the same section; section-relative 'sect+off' when the section has none)."""
    secs = [s for s in m.secs if s['size'] and s['name'] != '__text']
    syms = sorted((x['value'], x['name']) for x in m.syms if x['sect'] and x['name'] and any(s['addr'] <= x['value'] < s['addr'] + s['size'] for s in secs))
    import bisect
    keys = [v for v, n in syms]
    def res(addr):
        for s in secs:
            if s['addr'] <= addr < s['addr'] + s['size']:
                i = bisect.bisect_right(keys, addr) - 1
                if i >= 0 and s['addr'] <= syms[i][0]: return '%s+%x' % (syms[i][1], addr - syms[i][0])
                return '%s.%s+%x' % (s['seg'], s['name'], addr - s['addr'])
        return None
    return res
def sx(v): return v - 0x10000 if v & 0x8000 else v
def norm(m, byaddr, a, b, dres0):
    dres = lambda ad: dres0(ad) or ('FN+%x' % (ad - a) if a <= ad < b else None)   # a jump table inside the function's own extent: function-relative
    ins = list(md.disasm(m.read(a, b - a), a)); out = []
    # pass 1: constants held in registers by lis (+addi/ori), and the effective addresses of the memory operands / addi that use them
    regs = {}; sym = {}; lisuse = set(); lrc = None   # regs: reg -> (value, frozenset of defining instruction indices); lrc = known link-register value (PIC `bdnzl .+4` / `bcl 20,31,.+4` then mflr)
    for k, i in enumerate(ins):
        mn, o = i.mnemonic, i.op_str.replace(' ', ''); f = o.split(',')
        if mn in ('bdnzl', 'bcl') and f[-1].startswith('0x') and int(f[-1], 16) == i.address + 4: lrc = i.address + 4; continue
        if mn == 'mflr' and lrc is not None: regs[f[0]] = (lrc, frozenset([k])); continue
        if mn == 'lis' and len(f) == 2: regs[f[0]] = ((int(f[1], 0) << 16) & 0xffffffff, frozenset([k])); continue
        if mn == 'addis' and len(f) == 3 and f[1] in regs: regs[f[0]] = ((regs[f[1]][0] + (int(f[2], 0) << 16)) & 0xffffffff, regs[f[1]][1] | {k}); continue
        mm = re.match(r'^(-?(?:0x)?[0-9a-f]+)\((r\d+)\)$', f[-1]) if f else None
        if mm and mm.group(2) in regs and mn[:2] in ('lw', 'lf', 'lb', 'lh', 'st', 'la'):
            ad = (regs[mm.group(2)][0] + int(mm.group(1), 0)) & 0xffffffff
            r = dres(ad)
            if r: sym[k] = r; lisuse |= regs[mm.group(2)][1]
        if mn in ('addi', 'ori') and len(f) == 3 and f[1] in regs:
            v = int(f[2], 0); ad = (regs[f[1]][0] + (v if mn == 'addi' else (v & 0xffff))) & 0xffffffff
            r = dres(ad)
            if r: sym[k] = r; lisuse |= regs[f[1]][1]
            regs[f[0]] = (ad, regs[f[1]][1]); continue
        if mn and f and f[0] in regs and not (mn[:2] == 'st' or mn[:3] in ('cmp', 'mtc', 'mtl', 'fcm') or mn[0] == 'b'): regs.pop(f[0], None)
    # flow-insensitive: a `lis rX,imm` with the same register and immediate as one whose consumer resolved defines the same data base on another path
    used_keys = {(ins[q].op_str.replace(' ', '')) for q in lisuse if ins[q].mnemonic in ('lis', 'addis')}
    for q, x in enumerate(ins):
        if x.mnemonic in ('lis', 'addis') and x.op_str.replace(' ', '') in used_keys: lisuse.add(q)
    for k, i in enumerate(ins):
        mn, o = i.mnemonic, i.op_str
        if mn in ('bl', 'b') and o.startswith('0x'):
            t = int(o, 16); out.append('%s %s' % (mn, 'J%d' % ((t - a) // 4 - k) if a <= t < b else byaddr.get(t, 'T?'))); continue
        if mn[0] == 'b' and o and '0x' in o.split(',')[-1] and mn not in ('bctr', 'bctrl', 'blr', 'blrl'):
            ps = o.split(','); t = int(ps[-1].strip(), 16); out.append('%s %s J%d' % (mn, ','.join(x.strip() for x in ps[:-1]), (t - a) // 4 - k)); continue
        oo = o.replace(' ', '')
        if k in lisuse and False: pass
        if mn in ('lis', 'addis') and k in lisuse: out.append('%s %s,<hi>' % (mn, ','.join(oo.split(',')[:-1]))); continue
        if mn == 'lis' and k not in lisuse:   # a `lis` whose register is overwritten before any read on EVERY path is a dead write: its immediate is the high half of a data address that moved with the layout
            R = oo.split(',')[0]; addr2idx = {x.address: q for q, x in enumerate(ins)}
            def dead(j, seen):
                while j < len(ins):
                    if j in seen: return True
                    seen.add(j); x = ins[j]; jm, jo = x.mnemonic, x.op_str.replace(' ', ''); jf = jo.split(',')
                    if jm == 'blr': return True
                    if jm in ('bctr', 'bctrl', 'mtctr', 'mtlr'): return False
                    srcs = jf if (jm[:2] == 'st' or jm[:3] == 'cmp' or jm[:4] == 'fcmp') else jf[1:]
                    if any(re.search(r'(^|[,(])' + R + r'($|[,)])', t) for t in srcs): return False
                    if jf and jf[0] == R and jm[:2] != 'st' and jm[:3] != 'cmp' and jm[0] != 'b': return True
                    if jm[0] == 'b' and jf and jf[-1].startswith('0x') and jm not in ('bl',):
                        t = addr2idx.get(int(jf[-1], 16))
                        if t is None: return False
                        if jm == 'b': j = t; continue
                        return dead(t, seen) and dead(j + 1, seen)
                    j += 1
                return False
            if dead(k + 1, set()): out.append('lis %s,<dead-hi>' % R); continue
        if mn == 'mflr' and k in lisuse: out.append('mflr %s <pic>' % oo); continue
        if k in sym:
            f = oo.split(','); mm = re.match(r'^-?(?:0x)?[0-9a-f]+\((r\d+)\)$', f[-1])
            out.append('%s %s,@%s%s' % (mn, ','.join(f[:-1]), sym[k], '(' + mm.group(1) + ')' if mm else '')); continue
        out.append(mn + ' ' + oo)
    return out
ma, ba, fa = load(sys.argv[1]); mb, bb, fb = load(sys.argv[2]); da = datamap(ma); db = datamap(mb)
rows = []; cnt = collections.Counter()
for n in sorted(set(fa) | set(fb)):
    if n not in fb: rows.append((n, 'ONLY-A', 0, 0, 0, '')); cnt['ONLY-A'] += 1; continue
    if n not in fa: rows.append((n, 'ONLY-B', 0, 0, 0, '')); cnt['ONLY-B'] += 1; continue
    sa = norm(ma, ba, *fa[n], da); sb = norm(mb, bb, *fb[n], db)
    if sa == sb: cnt['SAME'] += 1; continue
    fr = lambda s: next((x for x in s if x.startswith('stwu r1,')), '')
    cls = 'SIZE' if len(sa) != len(sb) else 'STREAM'
    if fr(sa) != fr(sb): cls = 'FRAME'
    sm = difflib.SequenceMatcher(None, sa, sb, autojunk=False); nd = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != 'equal')
    first = next(((sa[i1:i1 + 1], sb[j1:j1 + 1]) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != 'equal'), ((), ()))
    rows.append((n, cls, len(sa), len(sb), nd, '%s | %s' % (first[0][0] if first[0] else '-', first[1][0] if first[1] else '-'))); cnt[cls] += 1
with open(sys.argv[3], 'w') as f:
    f.write('#function\tclass\tinsns_A\tinsns_B\tdiff_insns\tfirst_diff(A | B)\n')
    for r in rows: f.write('\t'.join(map(str, r)) + '\n')
print(dict(cnt), 'functions A', len(fa), 'B', len(fb))
