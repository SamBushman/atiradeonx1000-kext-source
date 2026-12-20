#!/usr/bin/env python3
"""r3live.py -- CFG-aware liveness of the callee's r3 at every direct call site (Fork G, Dec 20).
For each `bl T` (T in targets) follow ALL successors of the call site inside the caller until r3 is redefined (SAFE), a branch-out/blr/tail is reached (FORWARD: the caller returns the callee's r3 -> chase the caller's own callers), an instruction READS r3 (LIVE-READ), or a call/indirect call is reached with r3 live (LIVE-CALLARG: r3 is passed as the next callee's argument).
For `b T` (tail call) the caller forwards r3 (FORWARD).  FORWARD chains are chased to a fixed depth: callers of the forwarding function are examined the same way (bl sites: liveness; b sites: forward again; no direct caller: TOP:table/indirect).
Unknown: bctr (jump table / indirect) = UNKNOWN-PATH (reported, counted as a possible live path)."""
import sys, struct, re, collections
sys.path.insert(0, '/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import Cs, CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN
md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
CB = ('beq','bne','blt','bge','bgt','ble','bnl','bng','bdnz','bdz','bso','bns')
class Img:
    def __init__(s, path, lo, hi, owner):
        s.I = e.Img(path, 0); s.lo = lo; s.hi = hi; s.mem = bytes(s.I.mem[lo:hi]); s.owner = owner; s.cache = {}
        s.calls = collections.defaultdict(list)   # target -> [(site, 'bl'|'b')]
        for off in range(0, len(s.mem) - 3, 4):
            w = struct.unpack('>I', s.mem[off:off+4])[0]
            if w >> 26 == 18 and not w & 2:
                d = w & 0x3fffffc; d -= (1 << 26) if d & (1 << 25) else 0
                s.calls[(s.lo + off + d) & 0xffffffff].append((s.lo + off, 'bl' if w & 1 else 'b'))
    def ins(s, a):
        if a in s.cache: return s.cache[a]
        o = a - s.lo
        r = None
        if 0 <= o <= len(s.mem) - 4:
            L = list(md.disasm(s.mem[o:o+4], a)); r = (L[0].mnemonic, L[0].op_str) if L else ('.long', '')
        s.cache[a] = r; return r
def reads(m, o):
    f = [x.strip() for x in o.split(',')]
    if m.startswith(('st', 'cmp', 'mt', 'tw', 'dcb', 'icb')): return bool(re.search(r'\br3\b', o))
    if m.startswith(('lwz', 'lbz', 'lhz', 'lha', 'lfs', 'lfd', 'lwa')): return bool(re.search(r'\(r3\)', o))
    if m.startswith('b'): return False
    return any(x == 'r3' or '(r3)' in x for x in f[1:])
def writes(m, o):
    f = [x.strip() for x in o.split(',')]
    return bool(f) and f[0] == 'r3' and not m.startswith(('st', 'cmp', 'mt', 'b', 'tw', 'dcb', 'icb'))
def walk(img, site):
    """returns set of outcomes from the call at `site` (a bl): subset of SAFE, FORWARD, LIVE-READ:<a>, LIVE-CALLARG:<a>, UNKNOWN-PATH:<a>"""
    out = set(); seen = set(); work = [site + 4]; steps = 0
    while work:
        a = work.pop()
        while True:
            if a in seen: break
            seen.add(a); steps += 1
            if steps > 4000: out.add('UNKNOWN-PATH:budget'); return out
            q = img.ins(a)
            if q is None: out.add('UNKNOWN-PATH:%x outside' % a); break
            m, o = q
            if m == 'blr': out.add('FORWARD'); break
            if m in ('bctr',): out.add('UNKNOWN-PATH:%x bctr' % a); break
            if m in ('bl', 'bla', 'bctrl', 'blrl'): out.add('LIVE-CALLARG:%x' % a); break
            if m == 'b':
                try: t = int(o, 16)
                except ValueError: out.add('UNKNOWN-PATH:%x' % a); break
                if img.owner(t) != img.owner(site) and not (abs(t - site) < 0x2000 and img.owner(t) == '?'):
                    out.add('FORWARD'); break   # branch out of the caller = tail
                a = t; continue
            if m in CB or (m.endswith('lr') and m[:-2] in CB):
                if m.endswith('lr'): out.add('FORWARD'); a += 4; continue    # conditional return: the other arm continues
                try: t = int(o.split(',')[-1].strip(), 16)
                except ValueError: out.add('UNKNOWN-PATH:%x' % a); break
                work.append(t); a += 4; continue
            if reads(m, o) and not writes(m, o): out.add('LIVE-READ:%x %s %s' % (a, m, o)); break
            if reads(m, o): out.add('LIVE-READ:%x %s %s' % (a, m, o)); break
            if writes(m, o): out.add('SAFE'); break
            a += 4
    return out
def chase(img, target, depth, seen, report, label):
    for site, kind in img.calls.get(target, []):
        own = img.owner(site)
        if kind == 'b': res = {'FORWARD'}
        else: res = walk(img, site)
        bad = sorted(x for x in res if x.startswith(('LIVE', 'UNKNOWN')))
        if bad: report.append((label, hex(site), own, kind, bad))
        if 'FORWARD' in res:
            start = img.owner_start(site)
            if start is None: report.append((label, hex(site), own, kind, ['FORWARD: caller start unknown (heuristic)'])); continue
            if start in seen: continue
            seen.add(start)
            if not img.calls.get(start): report.append((label, hex(site), own, kind, ['TOP: %s forwarded to table/indirect entry (no direct callers)' % own])); continue
            if depth > 0: chase(img, start, depth - 1, seen, report, label + '>' + own)
            else: report.append((label, hex(site), own, kind, ['FORWARD depth exhausted at %s' % own]))
