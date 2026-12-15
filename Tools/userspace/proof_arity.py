#!/usr/bin/env python3
"""proof_arity.py - which argument registers r3..r10 can a function READ before writing them (path-sensitive, conservative).

reads(img, addr): set of r3..r10 that some path may read before that path writes them. A register not in the set is DEAD on entry: a caller that passes a
different value in it cannot change the callee's behaviour (used by proof_smt.py for tail calls that differ only in dead argument registers).
Conservative: indirect branch/call (bctr, bctrl, blrl), unresolved callee, instruction capstone cannot decode, path explosion => all of r3..r10 live.
Direct bl/b-out to an in-image function: recursive (memoised, depth 6); to an import stub: KNOWN arity table below, else all live.
After a call r3..r12 count as written (volatile/return); a tail `b` out is a call whose result is the function's return."""
import struct
import capstone

ARGS = set(range(3, 11))
KNOWN = {'__ZdaPv': 1, '__ZdlPv': 1, '__Znwm': 1, '__Znam': 1, '__Znwj': 1, '__Znaj': 1, '_free': 1, '_malloc': 1, '__ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvm': 2,
         '__ZNSt24__default_alloc_templateILb1ELi0EE8allocateEm': 1, '_memcpy': 3, '_memset': 3, '_memmove': 3, '_strlen': 1, '_strcmp': 2, '_bzero': 2}
_cs = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32 | capstone.CS_MODE_BIG_ENDIAN)
_cs.detail = True


X_ARITH = {266, 10, 138, 8, 136, 40, 104, 235, 75, 11, 491, 459, 202, 234, 200, 232}      # rD <- f(rA, rB) (OE bit ignored)
X_LOGIC = {28, 444, 316, 124, 60, 412, 476, 284, 26, 954, 922, 24, 536, 792, 824, 986, 58, 413, 316, 1014 - 1014 + 539, 570 - 570 + 27}  # rA <- f(rS, rB)
X_LOADX = {23, 87, 279, 343, 20, 55, 119, 311, 375, 534, 790}                              # rD <- mem[rA|0 + rB]
X_STOREX = {151, 215, 407, 150, 183, 247, 439, 662, 918}                                   # mem[rA|0 + rB] <- rS
UNKNOWN = None


def _regs(w):
    """(reads, writes) of general registers, or None when the encoding is not understood (caller treats as: reads everything unwritten)"""
    op = w >> 26
    d, a, b = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    A0 = (lambda: set() if a == 0 else {a})
    if op in (14, 15):
        return A0(), {d}
    if op in (12, 13, 8, 7):
        return {a}, {d}
    if op in (24, 25, 26, 27):
        return {d}, {a}
    if op in (28, 29):
        return {d}, {a}
    if op in (10, 11):
        return {a}, set()
    if op in (32, 34, 40, 42):
        return A0(), {d}
    if op in (33, 35, 41, 43):
        return {a}, {d, a}
    if op == 46:
        return A0(), set(range(d, 32))
    if op in (36, 38, 44):
        return {d} | A0(), set()
    if op in (37, 39, 45):
        return {d, a}, {a}
    if op == 47:
        return set(range(d, 32)) | A0(), set()
    if op in (48, 50, 49, 51):
        return (A0() if op in (48, 50) else {a}), (set() if op in (48, 50) else {a})
    if op in (52, 54, 53, 55):
        return A0() if op in (52, 54) else {a}, (set() if op in (52, 54) else {a})
    if op == 21:
        return {d}, {a}
    if op == 20:
        return {d, a}, {a}
    if op == 23:
        return {d, b}, {a}
    if op in (59, 63):
        return set(), set()          # FP arithmetic: no GPR access
    if op == 31:
        xo = (w >> 1) & 0x3ff
        xo9 = (w >> 1) & 0x1ff
        if xo in (0, 32):
            return {a, b}, set()
        if xo == 339:                # mfspr
            return set(), {d}
        if xo == 467:                # mtspr
            return {d}, set()
        if xo == 19:                 # mfcr
            return set(), {d}
        if xo in (144, 146, 83):     # mtcrf, mtmsr, mfmsr
            return ({d}, set()) if xo != 83 else (set(), {d})
        if xo9 in X_ARITH or xo in X_ARITH:
            if xo9 in (104, 202, 234, 200, 232):
                return {a}, {d}
            return {a, b}, {d}
        if xo in X_LOGIC:
            if xo in (954, 922, 986, 26, 58):
                return {d}, {a}
            if xo == 824:
                return {d}, {a}
            return {d, b}, {a}
        if xo in X_LOADX:
            return A0() | {b}, {d}
        if xo in X_STOREX:
            return {d, b} | A0(), set()
        return UNKNOWN
    return UNKNOWN


def _sx(v, b):
    return v - (1 << b) if v & (1 << (b - 1)) else v


class Arity:
    def __init__(self, img, sizes):
        """img: proof_static.Img with set_funcs; sizes: unused (img.funcs gives ranges)"""
        self.img, self.memo = img, {}

    def reads(self, addr, depth=0):
        if addr in self.memo:
            return self.memo[addr]
        if depth > 6:
            return set(ARGS)
        self.memo[addr] = set(ARGS)        # recursion guard: conservative while computing
        res = self._reads(addr, depth)
        self.memo[addr] = res
        return res

    def callee_reads(self, tgt, depth):
        r = self.img.resolve(tgt)
        if r is None:
            return set(ARGS)
        name, off = r
        if name.startswith('stub:'):
            k = KNOWN.get(name[5:])
            return set(range(3, 3 + k)) if k is not None else set(ARGS)
        if off != 0:
            return set(ARGS)
        a = next((f for f in self.img.funcs if f[2] == name), None)
        return self.reads(a[0], depth + 1) if a else set(ARGS)

    def _reads(self, addr, depth):
        img = self.img
        f = next((f for f in img.funcs if f[0] == addr), None)
        if f is None:
            return set(ARGS)
        lo, hi = f[0], f[1]
        ws = img.words(lo, hi - lo)
        if ws is None:
            return set(ARGS)
        live = set()
        seen = set()
        work = [(lo, frozenset())]
        steps = 0
        while work:
            pc, wr = work.pop()
            while True:
                steps += 1
                if steps > 20000:
                    return set(ARGS)
                if not (lo <= pc < hi):
                    # fell/branched out: tail call
                    live |= (self.callee_reads(pc, depth) - set(wr))
                    break
                key = (pc, wr)
                if key in seen:
                    break
                seen.add(key)
                w = ws[(pc - lo) // 4]
                op = w >> 26
                if op == 18:
                    tgt = (_sx(w & 0x03fffffc, 26) + (0 if (w >> 1) & 1 == 0 else -pc) + pc) & 0xffffffff
                    if (w >> 1) & 1:
                        tgt = _sx(w & 0x03fffffc, 26) & 0xffffffff
                    if w & 1:
                        live |= (self.callee_reads(tgt, depth) - set(wr))
                        wr = frozenset(wr | set(range(3, 13)))
                        pc += 4
                        continue
                    if lo <= tgt < hi:
                        pc = tgt
                        continue
                    live |= (self.callee_reads(tgt, depth) - set(wr))
                    break
                if op == 16:
                    tgt = (_sx(w & 0xfffc, 16) + pc) & 0xffffffff
                    if (w >> 1) & 1 or (w & 1):
                        return set(ARGS)
                    work.append((tgt, wr))
                    pc += 4
                    continue
                if op == 19:
                    xo = (w >> 1) & 0x3ff
                    if xo == 16 and not (w & 1):
                        bo = (w >> 21) & 31
                        if bo & 20 == 20:
                            break               # blr
                        pc += 4                 # conditional return: both continue / end
                        continue
                    return set(ARGS)           # bctr, bctrl, blrl, etc.
                rw = _regs(w)
                if rw is None:
                    if (w >> 26) in (4, 56, 57, 58, 60, 61, 62) or w == 0x60000000 and False:
                        return set(ARGS)
                    return set(ARGS)
                rd, wrt = rw
                live |= ((rd & ARGS) - set(wr))
                wr = frozenset(wr | wrt)
                pc += 4
        return live
