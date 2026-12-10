#!/usr/bin/env python3
"""frame_mem_stock_check.py LINK_TREE STOCK_DIS CORPUS_PPC_DIR FUNC... [--all] - #282 criterion 1: show from the STOCK disassembly that a memcpy/memset the corpus makes into a frame
object is the same write of the same size into the same stock frame object.

frame_adjacency_audit.py lists `MEM` hits: a constant-size memcpy/memset/memmove whose target is a local declared smaller than the size (the decompiler split one stock frame object
into several locals).  After rewrites.mirror_frame (link step) every such local lives in ONE `ghidra_frame[N]` array at its stock offset, so the access is `(char *)ghidra_frame + OFF`
and frame_mem_fit_audit.py proves OFF + size <= 8*N.  This tool adds the stock side for each site:
  * LINK_TREE  linked tree of the image (the output of link_corpus.py + fix_link_tree.py; part_*.c with `ghidra_frame`);
  * STOCK_DIS  `otool -tV` of the STOCK binary (addresses = the corpus's stock addresses);
  * CORPUS_PPC_DIR  Userspace/<X>/ppc (function name -> stock address and size from the `/* name @ 0xADDR (N bytes) */` headers).
For every function it lists the corpus sites (frame offset OFF, size) and the stock sites (`bl` to a memcpy/memset/memmove/bcopy stub with `li r5,SIZE` before it and the frame
address `addi rX,r1,K` of the destination / source), then matches them by size and checks that K - OFF is ONE constant B for the function (the mirror places the array at a fixed
distance from the stock r1).  Output per function: `OK name sites S matched M B=0x..` or `CHECK name ...` with the unmatched sites.  Exit status 1 if any CHECK."""
import re, sys, glob, collections

CALLS = ('_memcpy', '_memset', '_memmove', '_bcopy', '___memcpy', '___memset', '___memmove')


def parse_dis(path):
    d = {}
    for l in open(path, errors='replace'):
        m = re.match(r'^([0-9a-f]{8})\t(\S+)\t?(.*)$', l.rstrip('\n'))
        if m:
            mn, ops = m.group(2), m.group(3)
            q = [t.strip() for t in ops.split(',')]
            if mn == 'or' and len(q) == 3 and q[1] == q[2]: mn, ops = 'mr', q[0] + ',' + q[1]
            d[int(m.group(1), 16)] = (mn, ops)
    return d


def imm(s):
    s = s.strip()
    if s == '__mh_bundle_header': return 0       # otool prints the immediate 0 of `li rN,0` that way in a bundle
    try: return int(s, 0)
    except ValueError: return None


def stock_sites(dis, addr, size):
    """-> list of (size, [frame offsets K of r3/r4 operands seen], addr of bl)"""
    out = []; a = addr
    ins = [(x, dis[x]) for x in sorted(k for k in dis if addr <= k < addr + size)]
    fcopy = {'r1'}      # registers that hold a copy of the stack pointer (`or rX,r1,r1` in the prologue of a function with alloca: locals are then addressed rX+K)
    for y, (m2, o2) in ins:
        q = [t.strip() for t in o2.split(',')]
        if m2 == 'mr' and len(q) == 2 and q[1] == 'r1': fcopy.add(q[0])
    for idx, (x, (mn, ops)) in enumerate(ins):
        if mn != 'bl': continue
        if not any(('symbol stub for: ' + c) in ops for c in CALLS): continue
        regs = {}      # register -> ('li', value) | ('fr', K)
        for y, (m2, o2) in reversed(ins[max(0, idx - 24):idx]):
            if m2 in ('bl', 'b', 'blr', 'bctr', 'bctrl'): break
            p = [t.strip() for t in o2.split(',')]
            if m2 == 'li' and len(p) == 2 and p[0] not in regs: regs[p[0]] = ('li', imm(p[1]))
            elif m2 in ('addi', 'la') and len(p) == 3 and p[1] in fcopy and p[0] not in regs: regs[p[0]] = ('fr', imm(p[2]))
            elif m2 == 'mr' and len(p) == 2 and p[0] not in regs: regs[p[0]] = ('mr', p[1])
        wide = {}      # callee-saved registers loaded with a frame address anywhere earlier in the function (last assignment before the call wins): `addi r30,r1,K` ... `mr r3,r30`
        for y, (m2, o2) in ins[:idx]:
            p = [t.strip() for t in o2.split(',')]
            if m2 in ('addi', 'la') and len(p) == 3 and p[1] in fcopy: wide[p[0]] = ('fr', imm(p[2]))
            elif p and p[0] in wide and not (m2 == 'mr' and len(p) == 2 and p[1] in wide and False): wide.pop(p[0], None) if m2 not in ('stw', 'stb', 'sth', 'stfs', 'stfd', 'cmpw', 'cmpwi', 'cmplw', 'cmplwi', 'stwu', 'stmw') else None
        def res(r, depth=0):
            v = regs.get(r) or wide.get(r)
            if v and v[0] == 'mr' and depth < 4: return res(v[1], depth + 1)
            return v
        n = res('r5')
        fr = [res(r)[1] for r in ('r3', 'r4') if res(r) and res(r)[0] == 'fr']
        out.append((n[1] if n and n[0] == 'li' else None, fr, x))
    return out


REF = re.compile(r'\(\(?(?:unsigned char|char) \*\)\s*ghidra_frame\s*\+\s*(\d+)\)')
CALL = re.compile(r'\b(_memcpy|_memset|_memmove|_bcopy)\s*\(([^;]*?)\)\s*;')


def link_sites(tree, fname):
    out = []
    for f in sorted(glob.glob(tree + '/part_*.c')):
        L = open(f, errors='replace').read().split('\n'); cur = None
        for l in L:
            m = re.match(r'^[A-Za-z_][\w \*]*?\b([A-Za-z_]\w*)\(.*\)$', l)
            if m and not l.startswith(' '): cur = m.group(1)
            if cur != fname: continue
            for c in CALL.finditer(l):
                args = [a.strip() for a in re.split(r',(?![^()]*\))', c.group(2))]
                if len(args) < 3: continue
                try: n = int(args[2], 0)
                except ValueError: continue
                offs = [int(REF.search(a).group(1)) for a in args[:2] if REF.search(a)]
                if offs: out.append((n, offs))
    return out


def corpus_addr(ppc, fname):
    for f in sorted(glob.glob(ppc + '/part_*.c')):
        for l in open(f, errors='replace'):
            m = re.match(r'/\* %s @ 0x([0-9a-fA-F]+) \((\d+) bytes\)' % re.escape(fname), l)
            if m: return int(m.group(1), 16), int(m.group(2))
    return None


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    tree, disf, ppc = args[:3]; funcs = args[3:]
    dis = parse_dis(disf); bad = 0
    for fn in funcs:
        ca = corpus_addr(ppc, fn)
        if not ca: print('CHECK %s: not in corpus headers' % fn); bad += 1; continue
        cs = link_sites(tree, fn); ss = stock_sites(dis, ca[0], ca[1])
        # B candidates from size matches
        cnt = collections.Counter()
        for n, offs in cs:
            for sn, fr, _ in ss:
                if sn == n:
                    for k in fr:
                        for o in offs: cnt[k - o] += 1
        if not cnt: print('CHECK %s: corpus sites %s, stock sites %s, no size match' % (fn, cs, [(s[0], s[1]) for s in ss])); bad += 1; continue
        B = cnt.most_common(1)[0][0]
        un = []; mt = 0
        pool = list(ss)
        for n, offs in cs:
            hit = None
            for s in pool:
                if s[0] == n and any((o + B) in s[1] for o in offs): hit = s; break
            if hit: mt += 1          # (not consumed: the compiler may duplicate or merge identical copies, so the NUMBER of sites can differ; every corpus write must still have a stock write of the same size at the same frame offset)
            else: un.append((n, offs))
        st = 'OK' if not un else 'CHECK'
        if un: bad += 1
        unused = [(s_[0], s_[1]) for s_ in ss if s_[0] is not None and not any(s_[0] == n and any((o + B) in s_[1] for o in offs) for n, offs in cs)]
        print('%s %s corpus-sites %d stock-sites %d matched %d B=%#x%s%s' % (st, fn, len(cs), len(ss), mt, B, '' if not un else '  UNMATCHED corpus (size, frame offsets) ' + str(un),
              '' if not unused else '  stock writes with no corpus counterpart (size, K): %s' % unused))
    return 1 if bad else 0


sys.exit(main())
