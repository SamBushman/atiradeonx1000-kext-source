#!/usr/bin/env python3
"""getoffset_stackread.py - #321: which stack word does _PPCRuntimeCompilerGetOffsetInRegister read when the record's +4 index is past the 36-byte copy?
Runs ONLY the function (88 bytes) of the stock and of a rebuilt image under unicorn (PPC32 BE): memcpy is a hook, the stack is pre-filled with a byte
pattern (two different patterns), the record index runs over 0..0x50.  Prints, for each index, the address of the lbz relative to the entry SP, which
frame region it falls in, and whether the result depends on the fill word.  Code words are the ones otool -t prints (hex given below / read from files).
usage: getoffset_stackread.py STOCK_WORDS.hex REBUILT_WORDS.hex     (each: 22 big-endian hex words of the function, whitespace separated)
"""
import sys, os, struct
sys.path.insert(0, os.path.expanduser('~/g5logs/fnf_237/pypkgs'))
from unicorn import *
from unicorn.ppc_const import *
STACK_TOP = 0x7f000000; STACK_SIZE = 0x10000; ENTRY_SP = STACK_TOP - 0x1000
STOP = 0x70000000; TABLE = 0x50010000; COMP = 0x50000000
def run(words, base, memcpy_stub, idx, fill):
    uc = Uc(UC_ARCH_PPC, UC_MODE_32 | UC_MODE_BIG_ENDIAN)
    code = b''.join(struct.pack('>I', w) for w in words)
    uc.mem_map(base & ~0xfff, ((len(code) + (base & 0xfff) + 0xfff) & ~0xfff)); uc.mem_write(base, code)
    uc.mem_map(memcpy_stub & ~0xfff, 0x1000)
    uc.mem_map(STACK_TOP - STACK_SIZE, STACK_SIZE); uc.mem_write(STACK_TOP - STACK_SIZE, bytes([fill]) * STACK_SIZE)
    uc.mem_map(0x50000000, 0x20000)
    # compiler block: record index 1 at COMP+0x38: +4 = idx, +8 = TABLE ptr, +0x10.. = byte array (in-range bytes -> table slot 0)
    rec = COMP + 0x38
    uc.mem_write(rec + 4, struct.pack('>I', idx)); uc.mem_write(rec + 8, struct.pack('>I', TABLE))
    for i in range(256): uc.mem_write(TABLE + 4 * i, struct.pack('>I', 0x1000 + i))
    uc.mem_map(STOP & ~0xfff, 0x1000)
    reads = []
    def on_read(u, access, addr, size, value, ud):
        if STACK_TOP - STACK_SIZE <= addr < STACK_TOP: reads.append((addr, size))
    uc.hook_add(UC_HOOK_MEM_READ, on_read)
    def on_code(u, addr, size, ud):
        if addr == memcpy_stub:
            d, s, n = u.reg_read(UC_PPC_REG_3), u.reg_read(UC_PPC_REG_4), u.reg_read(UC_PPC_REG_5)
            u.mem_write(d, bytes(u.mem_read(s, n))); u.reg_write(UC_PPC_REG_PC, u.reg_read(UC_PPC_REG_LR))
    uc.hook_add(UC_HOOK_CODE, on_code, begin=memcpy_stub, end=memcpy_stub)
    uc.reg_write(UC_PPC_REG_1, ENTRY_SP); uc.reg_write(UC_PPC_REG_3, COMP); uc.reg_write(UC_PPC_REG_4, 1)
    uc.reg_write(UC_PPC_REG_LR, STOP)
    uc.emu_start(base, STOP)
    return uc.reg_read(UC_PPC_REG_3), reads
def words(path): return [int(x, 16) for x in open(path).read().split()]
def region(off):   # off = address relative to the SP at entry; the frame is 0x80 bytes below it
    f = off + 0x80  # relative to the SP after stwu
    if 0x40 <= f < 0x64: return 'copy'
    if 0x64 <= f < 0x70: return 'frame padding (never written by the function)'
    if 0x70 <= f < 0x80: return 'saved r28..r31 (caller values, written by the function prologue)'
    if 0x80 <= f < 0x88: return 'caller frame back-chain/CR save'
    if 0x88 <= f < 0x8c: return 'saved LR word (high byte = first byte of the return address)'
    return 'caller frame beyond'
if __name__ == '__main__':
    imgs = [('stock', words(sys.argv[1]), 0x97bda07c, 0x97c1e060), ('rebuilt', words(sys.argv[2]), 0x704a0, 0xcefa8)]
    for name, w, base, stub in imgs:
        print('==', name)
        for idx in list(range(0x18, 0x30)) + [0x38, 0x3c, 0x40, 0x44, 0x48, 0x50]:
            r = {}
            for fill in (0x00, 0xA5):
                r[fill] = run(w, base, stub, idx, fill)
            lb = [a for a, s in r[0xA5][1] if s == 1]
            off = (lb[-1] - ENTRY_SP) if lb else None
            print('idx 0x%02x: lbz at entry-SP%+#x (%s)  result fill00=%#x fillA5=%#x  fill-dependent=%s' % (idx, off if off is not None else 0, region(off) if off is not None else '-', r[0x00][0], r[0xA5][0], r[0x00][0] != r[0xA5][0]))
