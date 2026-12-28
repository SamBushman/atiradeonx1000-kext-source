#!/usr/bin/env python3
"""Enumerate every indirect call of the arbEmitRecord dispatch slots (ctx+0x1524..0x156c) in a GLDriver image and walk the CFG
from each call to the first r3 event on every path.  usage: scan_sites.py IMG OUT.tsv   (fork G, Dec 28)"""
import sys, re, collections, bisect
sys.path.insert(0, '/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
img = e.Img(sys.argv[1], 0); md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
SLOT = {0x1524:'2Src_op01',0x1528:'1Src_op02',0x152c:'2Src_op02',0x1530:'2Src_op03',0x1534:'3Src_op04',0x1538:'3Src_op0b',0x153c:'3Src_op0c',
        0x1540:'2Src_op08',0x1544:'2Src_op07',0x1548:'2Src_op0a',0x154c:'2Src_op09',0x1550:'1Src_op0e',0x1554:'1Src_op47',0x1558:'1Src_op49',
        0x155c:'1Src_op4b',0x1560:'1Src_op43',0x1564:'2Src_op45',0x1568:'2Src_op4f',0x156c:'3Src_op44'}
assert len(SLOT) == 19
INS = {}; TEXT = []
for s in img.sects:
    if s[0] not in ('__text', '__textcoal_nt'): continue
    lo, sz = s[1], s[2]; TEXT.append((lo, lo + sz))
    for p in range(lo, lo + sz, 4):   # word by word: capstone's bulk disasm stops at the first undecodable word
        for i in md.disasm(bytes(img.mem[p:p + 4]), p): INS[i.address] = i
ADDRS = sorted(INS)
import glob, os
funcs = sorted((v, n) for n, t, v in img.syms if (t & 0xe) == 0xe and any(a <= v < b for a, b in TEXT))
if len(funcs) < 1000:   # stripped stock image: take names/extents from the decompile corpus comments  /* name @ 0xADDR (N bytes) */
    funcs = []; FEND = {}
    for pf in sorted(glob.glob(os.path.expanduser('~/g5logs/proof_ledger/wt/Userspace/ATIRadeonX1000GLDriver/ppc/part_0*.c'))):
        for mm in re.finditer(r'/\* (\S+) @ 0x([0-9a-f]+) \((\d+) bytes\)', open(pf, errors='replace').read()):
            funcs.append((int(mm.group(2), 16), mm.group(1))); FEND[int(mm.group(2), 16)] = int(mm.group(2), 16) + int(mm.group(3))
    funcs = sorted(set(funcs))
FA = [f[0] for f in funcs]
def fname(a):
    k = bisect.bisect_right(FA, a) - 1
    return (funcs[k][1], funcs[k][0]) if k >= 0 else ('?', 0)
R = re.compile(r'\br(\d+)\b')
FEND = globals().get('FEND', {})
LOADS = {'lwz','lbz','lhz','lha','lwzx','lbzx','lhzx','lhax','lwarx'}
LOADU = {'lwzu','lbzu','lhzu','lhau','lwzux','lbzux','lhzux','lhaux'}
NOW = {'cmpw','cmpwi','cmplw','cmplwi','cmpd','cmpdi','mtctr','mtlr','mtcrf','mtspr','mtxer'}
def regs(i):
    return [int(x) for x in R.findall(i.op_str)]
def r3ev(i):
    """return 'USE','DEF','NONE','CALL','RET','BR' for r3"""
    m = i.mnemonic.rstrip('+-').rstrip('.'); ops = i.op_str; rs = regs(i)
    if m in ('bl','bctrl','blrl','bctrl','sc') or m.endswith('l') and m.startswith('b') and m not in ('blt','ble','bgt','bge','bne','beq','bdnzl') and False: return 'CALL'
    if m in ('bl','bla','bctrl','blrl','bdnzl','bdzl') or m in ('bltl','blel','bgtl','bgel','bnel','beql','bnsl','bsol','bltctrl','bgtctrl','beqctrl','bnectrl','bnelr','beqlr','bltlr','bgtlr','blelr','bgelr') and False: return 'CALL'
    if m in ('bl','bla','bctrl','blrl'): return 'CALL'
    if m.startswith('b'): return 'BR'
    if 3 not in rs: return 'NONE'
    if m.startswith('st') or m in NOW or m.startswith('cmp') or m.startswith('tw') or m.startswith('dcb') or m.startswith('icb'):
        return 'USE'
    if m == 'lmw': return 'DEF' if rs[0] <= 3 else ('USE' if rs[-1] == 3 else 'NONE')
    first = rs[0] == 3 and re.match(r'\s*r3\b', ops)
    mem = re.search(r'\((r\d+)\)', ops)
    if m in LOADS | LOADU:
        base_uses = (mem and mem.group(1) == 'r3') or (m.endswith('x') or m.endswith('ux')) and 3 in rs[1:]
        if base_uses: return 'USE'
        return 'DEF' if first else 'NONE'
    if m in ('rlwimi','rldimi','mtcrf'): return 'USE'
    if first:
        return 'USE' if 3 in rs[1:] else 'DEF'
    return 'USE'
FSET = set(FA)
def fbounds(a):
    nm, fa = fname(a)
    if fa in FEND: return nm, fa, FEND[fa]
    k = bisect.bisect_right(FA, a)
    return nm, fa, (funcs[k][0] if k < len(funcs) else fa + 0x10000)
def bctr_targets(i):
    """resolve `lis/addi rT; lwzx r0,rI,rT; add r0,r0,rT; mtctr r0; bctr` jump tables. returns list or None"""
    a = i.address; hi = lo = None; K = None; rT = None; hiB = None
    for back in range(1, 30):
        j = INS.get(a - 4 * back)
        if j is None: break
        m = j.mnemonic; o = j.op_str
        if m == 'add' and rT is None:
            mo = re.match(r'(r\d+), (r\d+), (r\d+)$', o)
            if mo: rT = mo.group(3)
        mo = re.match(r'(r\d+), (r\d+), (-?0x[0-9a-f]+|-?\d+)$', o)
        if rT and m == 'addi' and mo and mo.group(1) == rT and lo is None: lo = int(mo.group(3), 0)
        if rT and m in ('lis', 'addis') and hi is None:
            mo = re.match(r'(r\d+), (?:(r\d+), )?(-?0x[0-9a-f]+|-?\d+)$', o)
            if mo and mo.group(1) == rT: hi = int(mo.group(3), 0); hiB = mo.group(2) if m == 'addis' else None
        if m in ('cmplwi', 'cmpwi') and K is None:
            mo = re.search(r', (\d+|0x[0-9a-f]+)$', o)
            if mo: K = int(mo.group(1), 0)
        if hi is not None and lo is not None and K is not None: break
    if hi is None or lo is None or K is None: return None
    if hiB is not None and hiB != 'r0':
        pic = None
        for back in range(1, 800):
            j = INS.get(a - 4 * back)
            if j is None: continue
            if j.mnemonic == 'mflr' and j.op_str == hiB:
                for b2 in range(1, 12):
                    pj = INS.get(a - 4 * back - 4 * b2)
                    if pj is not None and pj.mnemonic in ('bcl', 'bdnzl', 'bl') and int(pj.op_str.split()[-1], 0) == pj.address + 4: pic = pj.address + 4; break
                break
        if pic is None: return None
        base = (pic + (hi << 16) + lo) & 0xffffffff
    else:
        base = ((hi << 16) + lo) & 0xffffffff
    out = []
    for n in range(K + 1):
        off = int.from_bytes(img.mem[base + 4 * n: base + 4 * n + 4], 'big'); t = (base + off) & 0xffffffff
        if t not in INS: return None
        out.append(t)
    return out
def succ(i):
    m = i.mnemonic.rstrip('+-'); a = i.address; nxt = a + 4
    if m == 'b': return [int(i.op_str, 0)], False
    if m in ('blr', 'bctr'): return [], True
    if m.startswith('b') and m not in ('bl', 'bla', 'bctrl', 'blrl'):
        t = []
        try: t.append(int(i.op_str.split()[-1], 0))
        except Exception: pass
        return t + [nxt], False
    return [nxt], False
def walk(start, fn_lo, fn_hi, budget=6000):
    out = collections.Counter(); ex = {}; seen = set(); stack = [start]; n = 0
    while stack:
        a = stack.pop()
        while True:
            if a in seen: break
            seen.add(a); n += 1
            if n > budget: out['BUDGET'] += 1; ex.setdefault('BUDGET', hex(a)); return out, ex
            i = INS.get(a)
            if i is None: out['LEFT-TEXT'] += 1; ex.setdefault('LEFT-TEXT', hex(a)); break
            m = i.mnemonic.rstrip('+-'); ev = r3ev(i)
            if ev == 'DEF': out['DEF'] += 1; ex.setdefault('DEF', hex(a) + ' ' + m + ' ' + i.op_str); break
            if ev == 'USE': out['USE'] += 1; ex.setdefault('USE', hex(a) + ' ' + m + ' ' + i.op_str); break
            if ev == 'CALL': out['CALL-ARG'] += 1; ex.setdefault('CALL-ARG', hex(a) + ' ' + m + ' ' + i.op_str); break
            if m == 'blr': out['RET-R3'] += 1; ex.setdefault('RET-R3', hex(a)); break
            if m == 'bctr':
                ts = bctr_targets(i)
                if ts is None: out['BCTR-UNRESOLVED'] += 1; ex.setdefault('BCTR-UNRESOLVED', hex(a)); break
                for t in ts: stack.append(t)
                break
            if m == 'b':
                t = int(i.op_str, 0)
                if t in FSET and t != fn_lo: out['TAILCALL'] += 1; ex.setdefault('TAILCALL', hex(a) + ' -> ' + hex(t)); break
            ss, term = succ(i)
            if term or not ss: break
            if len(ss) == 2:
                if ss[0] in FSET and ss[0] != fn_lo: out['COND-EXIT'] += 1; ex.setdefault('COND-EXIT', hex(a) + ' -> ' + hex(ss[0]))
                else: stack.append(ss[0])
                a = ss[1]; continue
            a = ss[0]
    return out, ex
def base_is_data(a, rb):
    """base register set by lis/addis(+nonzero hi) or a PIC mflr within the previous 14 instructions => image data address, not the ctx"""
    for back in range(1, 15):
        j = INS.get(a - 4 * back)
        if j is None: return False
        m = j.mnemonic; o = j.op_str
        if o.startswith(rb + ','):
            if m in ('lis', 'addis'):
                mo = re.search(r'(-?0x[0-9a-f]+|-?\d+)$', o)
                return bool(mo and int(mo.group(1), 0) != 0)
            return False
        if m in ('b', 'blr', 'bctr'): return False
    return False
LD = re.compile(r'(r\d+), (-?0x[0-9a-f]+|-?\d+)\((r\d+)\)$')
loads = []   # (slot, load_addr)
for a in ADDRS:
    i = INS[a]
    if i.mnemonic != 'lwz': continue
    mo = LD.match(i.op_str)
    if not mo: continue
    d = int(mo.group(2), 0)
    for base in (0, 0x240):
        if d + base in SLOT and (base == 0x240 or d >= 0x1500) and not base_is_data(a, mo.group(3)): loads.append((d + base, a, mo.group(1), base))
sites = {}   # (slot, bctrl_addr) -> load addr
nocall = []  # (slot, load addr, fn, why)
VOL = set(range(3, 13)) | {0}
NODEF = ('st', 'cmp', 'b', 'mt', 'tw', 'dcb', 'icbi', 'sync', 'isync', 'eieio', 'cr', 'mcrf', 'sc', 'nop', 'fcmp', 'lfs', 'lfd', 'stf')
def gdef(j):
    """destination GPR of an instruction (first operand), or None"""
    m = j.mnemonic.rstrip('+-.')
    if m.startswith(NODEF) and m not in ('mtctr',) : return None
    if m in ('lmw',): return None
    mo = re.match(r'(r\d+)\b', j.op_str)
    return mo.group(1) if mo else None
SPILL = re.compile(r'(r\d+), (-?0x[0-9a-f]+|-?\d+)\(r1\)$')
def spill(j, S):
    """stack spill/reload of tracked values. returns (S, handled)"""
    m = j.mnemonic.rstrip('+-'); mo = SPILL.match(j.op_str)
    if not mo: return S, False
    key = 'sp' + str(int(mo.group(2), 0))
    if m == 'stw': 
        if mo.group(1) in S: return S | {key}, True
        return S - {key}, False
    if m == 'lwz' and key in S: return S | {mo.group(1)}, True
    return S, False
def find_bctrl(p0):
    found = set(); seen = set(); st = [p0 + 4]; n = 0
    while st:
        p = st.pop()
        while p not in seen and n < 200:
            seen.add(p); n += 1; j = INS.get(p)
            if j is None: break
            m = j.mnemonic.rstrip('+-')
            if m == 'bctrl': found.add(p); break
            if m == 'mtctr' and p != p0: break
            if m in ('blr', 'bctr'): break
            ss, term = succ(j)
            if term or not ss: break
            for t in ss[:-1]: st.append(t)
            p = ss[-1]
    return found
def track(a, RR):
    """forward dataflow over the CFG from the slot load: which bctrl calls consume the value, where does it escape"""
    calls = set(); esc = []; cmpo = 0; seen = set(); stack = [(a + 4, frozenset([RR]))]; n = 0
    while stack:
        p, S = stack.pop()
        while True:
            if (p, S) in seen or not S: break
            seen.add((p, S)); n += 1
            if n > 6000: esc.append('BUDGET'); break
            j = INS.get(p)
            if j is None: break
            m = j.mnemonic.rstrip('+-'); o = j.op_str; rs = ['r%d' % x for x in regs(j)]
            used = [x for x in rs if x in S]
            S0 = S
            S, hd = spill(j, S)
            if hd: used = []
            if m == 'mtctr' and o in S:
                fb = find_bctrl(p)
                if fb: calls |= fb
                else: esc.append('CTR-NO-BCTRL@' + hex(p))
                S = S - {o} if o not in ('r0',) else S
            elif m == 'mr' and o.split(', ')[1] in S:
                S = S | {o.split(', ')[0]}
            elif m.startswith('cmp') and used:
                cmpo += 1
            elif used and not m.startswith('b'):
                dest = rs[0] if rs else None
                if m.startswith(('st',)) or (m not in ('lwz','lbz','lhz','lwzx','li','lis') and True):
                    # value read by a non-compare, non-mr instruction => it flows somewhere (store/arith/arg): escape
                    if not (dest in S and m in ('lwz','lbz','lhz','lwzx','li','lis','addi') and not [x for x in rs[1:] if x in S]):
                        esc.append('%s@%x %s %s' % ('ESC', p, m, o))
                if dest in S and (m in ('lwz','lbz','lhz','lwzx','li','lis','addi','add','rlwinm','slwi','srwi') ): S = S - {dest}
            elif rs and rs[0] in S and m in ('lwz','lbz','lhz','lwzx','li','lis','addi','add','rlwinm','slwi','srwi','lwzu') and not m.startswith('st'):
                S = S - {rs[0]}
            dd = gdef(j)
            if dd and dd in S and not (m == 'mr' and o.split(', ')[1] in S0): S = S - {dd}
            if m in ('bl', 'bla', 'bctrl', 'blrl'):
                if any(x in S for x in ('r3','r4','r5','r6','r7','r8','r9','r10')): esc.append('ARG@%x' % p)
                S = frozenset(x for x in S if x[0] != 'r' or int(x[1:]) not in VOL)
            if m == 'blr': break
            if m == 'bctr':
                ts = bctr_targets(j)
                if ts is None: esc.append('BCTR-UNRESOLVED@%x' % p)
                else:
                    for t in ts: stack.append((t, S))
                break
            ss, term = succ(j)
            if term or not ss: break
            if m == 'b' and not (ss[0] in INS): break
            if len(ss) == 2: stack.append((ss[0], S)); p = ss[1]; continue
            p = ss[0]
    return calls, esc, cmpo
for slot, a, RR, base in loads:
    nm, fa, fe = fbounds(a)
    calls, esc, cmpo = track(a, RR)
    for q in calls: sites.setdefault((slot, q), a)
    if not calls or esc:
        nocall.append((slot, a, nm, ('calls=%d ' % len(calls)) + ('cmp=%d ' % cmpo) + ';'.join(esc[:4])))

# pointer-to-slot-table: addi rP, rB, d  (d+0x240 or d in the table range) then lwz rX, k(rP)
ptrs = []
for a in ADDRS:
    i = INS[a]
    if i.mnemonic != 'addi': continue
    mo = re.match(r'(r\d+), (r\d+), (-?0x[0-9a-f]+|-?\d+)$', i.op_str)
    if not mo or mo.group(2) == 'r0' or mo.group(2) == 'r1': continue
    d = int(mo.group(3), 0)
    for base in (0, 0x240):
        if 0x1500 <= d + base <= 0x1580 and (base == 0x240 or d >= 0x1500) and not base_is_data(a, mo.group(2)): ptrs.append((a, mo.group(1), d + base, mo.group(2)))
ptr_extra = []
for a, RP, off, PB in ptrs:
    seen = set(); stack = [(a + 4, frozenset([RP]))]; n = 0; used = 0
    while stack:
        p, S = stack.pop()
        while (p, S) not in seen and S and n < 4000:
            seen.add((p, S)); n += 1; j = INS.get(p)
            if j is None: break
            m = j.mnemonic.rstrip('+-'); o = j.op_str
            mo = LD.match(o) if m == 'lwz' else None
            if m == 'lwzx':
                xo = o.split(', ')
                if len(xo) == 3 and (xo[1] in S or xo[2] in S):
                    calls, esc, cmpo = track(p, xo[0])
                    ptr_extra.append((off, p, fname(p)[0], 'INDEXED-LOAD-FROM-TABLE-PTR@%x calls=%d' % (p, len(calls)) + (' ' + ';'.join(esc[:3]) if esc else '') + ' ORIGIN=addi@%x base=%s' % (a, PB)))
                    for q in calls: sites.setdefault((off, q), p)
            if mo and mo.group(3) in S:
                k = int(mo.group(2), 0)
                if off + k in SLOT:
                    calls, esc, cmpo = track(p, mo.group(1)); used += 1
                    for q in calls: sites.setdefault((off + k, q), p)
                    if not calls or esc: ptr_extra.append((off + k, p, fname(p)[0], ('calls=%d cmp=%d ' % (len(calls), cmpo)) + ';'.join(esc[:4]) + ' ORIGIN=addi@%x base=%s' % (a, PB)))
            rs = ['r%d' % x for x in regs(j)]
            S0 = S
            S, hd = spill(j, S)
            dd = gdef(j)
            if dd and dd in S and not hd: S = S - {dd}
            if m == 'mr' and o.split(', ')[1] in S0: S = S | {o.split(', ')[0]}
            if hd: pass
            elif m == 'mr' and o.split(', ')[1] in S: S = S | {o.split(', ')[0]}
            elif rs and rs[0] in S and m in ('lwz', 'li', 'lis', 'addi', 'lwzx', 'mr', 'add') and not (mo and mo.group(3) in S and False): S = S - {rs[0]}
            if not hd and m.startswith('st') and rs and rs[0] in S: ptr_extra.append((off, p, fname(p)[0], 'PTR-STORED@%x %s %s ORIGIN=addi@%x base=%s' % (p, m, o, a, PB)))
            if m in ('bl', 'bla', 'bctrl', 'blrl'):
                if any(x in S for x in ('r3', 'r4', 'r5', 'r6', 'r7', 'r8', 'r9', 'r10')): ptr_extra.append((off, p, fname(p)[0], 'PTR-ARG@%x ORIGIN=addi@%x base=%s' % (p, a, PB)))
                S = frozenset(x for x in S if x[0] != 'r' or int(x[1:]) not in VOL)
            if m == 'blr': break
            if m == 'bctr':
                ts = bctr_targets(j)
                if ts is None: ptr_extra.append((off, p, fname(p)[0], 'PTR-BCTR-UNRESOLVED@%x ORIGIN=addi@%x base=%s' % (p, a, PB))); break
                for t in ts: stack.append((t, S))
                break
            ss, term = succ(j)
            if term or not ss: break
            if len(ss) == 2: stack.append((ss[0], S)); p = ss[1]; continue
            p = ss[0]
nocall += [(slot, a, nm, why) for slot, a, nm, why in ptr_extra]
res = []
for (slot, q), a in sorted(sites.items()):
    nm, fa, fe = fbounds(q)
    out, ex = walk(q + 4, fa, fe)
    bad = [k for k in out if k != 'DEF']
    verdict = 'COVERED' if not bad else 'UNCOVERED:' + ','.join(sorted(bad))
    res.append((SLOT[slot], hex(slot), hex(q), nm, hex(fa), verdict, ';'.join('%s=%d' % kv for kv in sorted(out.items())), ' | '.join('%s:%s' % kv for kv in sorted(ex.items()))))
for slot, a, nm, why in nocall:
    res.append((SLOT.get(slot, 'ptr@%x' % slot), hex(slot), hex(a), fname(a)[0], hex(fname(a)[1]), 'NOCALL' if not why.startswith('calls=0 cmp=0') or True else '', why, 'slot load: value %s' % ('never called' if why.startswith('calls=0') else 'called on some paths and escapes on others')))
with open(sys.argv[2], 'w') as f:
    f.write('slot\toffset\tcall_addr\tcaller\tcaller_addr\tverdict\tpath_outcomes\texamples\n')
    for r in sorted(res): f.write('\t'.join(r) + '\n')
c = collections.Counter((r[0], r[5].split(':')[0]) for r in res)
print(len(res), 'sites', len(funcs), 'funcs')
for k, v in sorted(c.items()): print(k, v)
