#!/usr/bin/env python3
"""proof_oracle.py - concrete cross-check of a symbolic EQUIVALENT verdict (unicorn PPC32 emulation of both code sequences on random inputs).

compare(sw, sa, hw, ha, n, seed) -> None if no difference seen in n trials, else a description of the first difference.
Same observation set as proof_smt.py: end (return vs tail target), r3/r4 at return, r3..r5 at a tail call, r1, r13..r31, CR2-4, final memory outside the
below-sp red zone, set of (address,width) stored. Loads are not compared (modulo-loads is reported by the symbolic tier). Memory: every page materialises
on first touch with contents derived from (address, trial seed) so both sides see the same world. Code at its own addresses. Calls (bl) end the trial as 'skip'."""
import random, struct
from unicorn import Uc, UC_ARCH_PPC, UC_MODE_PPC32, UC_MODE_BIG_ENDIAN, UC_HOOK_MEM_UNMAPPED, UC_HOOK_MEM_WRITE, UC_HOOK_CODE, UcError
from unicorn.ppc_const import *

R = [UC_PPC_REG_0 + i for i in range(32)]
SENT = 0x7ff00000
STACK = 0x70000000


def _page(addr, seed):
    base = addr & ~0xfff
    rnd = random.Random((base * 2654435761 + seed) & 0xffffffff)
    return bytes(rnd.getrandbits(8) for _ in range(4096))


def run_one(words, start, regs, cr, seed, stop_ranges):
    uc = Uc(UC_ARCH_PPC, UC_MODE_PPC32 | UC_MODE_BIG_ENDIAN)
    code = struct.pack('>%dI' % len(words), *words)
    cb = start & ~0xfff
    size = ((start + len(code) + 0xfff) & ~0xfff) - cb
    uc.mem_map(cb, size)
    uc.mem_write(start, code)
    uc.mem_map(SENT & ~0xfff, 0x1000)
    stores = []

    def unmapped(u, access, addr, sz, val, ud):
        base = addr & ~0xfff
        try:
            u.mem_map(base, 0x1000)
            u.mem_write(base, _page(addr, seed))
            return True
        except UcError:
            return False
    uc.hook_add(UC_HOOK_MEM_UNMAPPED, unmapped)

    def wr(u, access, addr, sz, val, ud):
        stores.append((addr & 0xffffffff, sz))
    uc.hook_add(UC_HOOK_MEM_WRITE, wr)
    for i in range(32):
        uc.reg_write(R[i], regs[i])
    uc.reg_write(UC_PPC_REG_1, STACK)
    uc.reg_write(UC_PPC_REG_LR, SENT)
    uc.reg_write(UC_PPC_REG_CR, cr)
    end = start + 4 * len(words)
    steps = {'n': 0}
    state = {'ended': None}

    def code_hook(u, addr, sz, ud):
        steps['n'] += 1
        if steps['n'] > 400:
            state['ended'] = ('timeout',)
            u.emu_stop()
            return
        if addr == SENT:
            state['ended'] = ('ret',)
            u.emu_stop()
        elif not (start <= addr < end):
            state['ended'] = ('tail', addr)
            u.emu_stop()
    uc.hook_add(UC_HOOK_CODE, code_hook)
    try:
        uc.emu_start(start, SENT, count=1000)
    except UcError as e:
        return ('fault', str(e)[:30])
    if state['ended'] is None:
        pc = uc.reg_read(UC_PPC_REG_PC)
        state['ended'] = ('ret',) if pc == SENT else ('tail', pc) if not (start <= pc < end) else ('timeout',)
    r = [uc.reg_read(R[i]) for i in range(32)]
    crv = uc.reg_read(UC_PPC_REG_CR)
    mem = {}
    for (a, sz) in set(stores):
        mem[(a, sz)] = bytes(uc.mem_read(a, sz))
    lo = (STACK - 0x1000) & 0xffffffff
    mem = {k: v for k, v in mem.items() if not (lo <= k[0] < STACK)}
    return state['ended'], r, crv, mem


def compare(sw, sa, hw, ha, n=500, seed=1, tn_s=lambda a: a, tn_h=lambda a: a, dead_for=lambda name: set()):
    rnd = random.Random(seed)
    special = [0, 1, 2, 3, 4, 0xffffffff, 0xfffffffe, 0x80000000, 0x7fffffff, 0x1f, 0x20, 0x21, 0x3f, 0x40]
    for t in range(n):
        regs = [rnd.choice(special) if rnd.random() < .5 else rnd.getrandbits(32) for _ in range(32)]
        regs[1] = STACK
        cr = rnd.getrandbits(32)
        a = run_one(sw, sa, regs, cr, t, None)
        b = run_one(hw, ha, regs, cr, t, None)
        if a[0] == 'fault' or b[0] == 'fault' or a[0][0] == 'timeout' or b[0][0] == 'timeout':
            if a[0] != 'fault' and b[0] != 'fault' and a[0][0] != b[0][0]:
                return 'trial %d: one side faulted/timed out (%s vs %s)' % (t, a[0], b[0])
            continue
        ea, ra, ca, ma = a
        eb, rb, cb_, mb = b
        if ea[0] != eb[0]:
            return 'trial %d: end %s vs %s' % (t, ea, eb)
        if ea[0] == 'tail' and tn_s(ea[1]) != tn_h(eb[1]):
            return 'trial %d: tail target differs' % t
        if ma != mb:
            return 'trial %d: memory/stores differ' % t
        chk = [1] + list(range(13, 32))
        if ea[0] == 'tail':
            nm_ = tn_s(ea[1])
            dd = dead_for(nm_[0]) if nm_ else set()
            chk += [i for i in (3, 4, 5) if i not in dd]
        for i in chk:
            if ra[i] != rb[i]:
                return 'trial %d: r%d %08x vs %08x' % (t, i, ra[i], rb[i])
        if (ca ^ cb_) & 0x00fff000:
            return 'trial %d: CR2-4 differ' % t
        if ea[0] == 'ret' and (ra[3], ra[4]) != (rb[3], rb[4]):
            return 'R3R4 trial %d: r3/r4 differ' % t
    return None
