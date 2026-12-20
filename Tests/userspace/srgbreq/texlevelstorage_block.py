#!/usr/bin/env python3
"""texlevelstorage_block.py (G, Dec 20): block-level test of the head3xx7 _gleTexLevelStorage sRGB pre-dispatch (0x4dc00..0x4dc70): r4 (internalformat) in, r4 out at 0x4dc70,
all 0..0x1ffff plus probes.  Expected (OpenGL2 #16): 0x8c40,0x8c41,0x8c48 -> 0x8051 RGB8; 0x8c42,0x8c43,0x8c49 -> 0x8058 RGBA8; 0x8c46,0x8c47,0x8c4a -> 0x8040 LUMINANCE8;
0x8c44,0x8c45,0x8c4b -> 0x8045 LUMINANCE8_ALPHA8; every other value passes through unchanged.  The stock function starts directly at the 0x85b9 test (stock 0x46708) and never rewrites r4
for these values.  BLOCK-LEVEL ONLY: the rest of the function is not executed (needs ctx); whole-function non-sRGB parity still rests on the compare-chain decode.  Run from ~/g5logs/g181/h7"""
import sys; sys.argv=[sys.argv[0],'0','0']; 
exec(open('/home/sam/g5logs/g181/wt_fix/Tests/userspace/srgbreq/reqtobase.py').read().split("S=mk(")[0])
H=mk('img/h7_gleng'); bad=[]; n=0
exp={0x8c40:0x8051,0x8c41:0x8051,0x8c48:0x8051,0x8c42:0x8058,0x8c43:0x8058,0x8c49:0x8058,0x8c46:0x8040,0x8c47:0x8040,0x8c4a:0x8040,0x8c44:0x8045,0x8c45:0x8045,0x8c4b:0x8045}
for x in list(range(0,0x20000))+[0x7fffffff,0x80000000,0xffffffff,0x80008c40]:
    H.reg_write(UC_PPC_REG_4,x); H.reg_write(UC_PPC_REG_1,0x4000f000)
    try: H.emu_start(0x4dc00,0x4dc70,0,200)
    except UcError: bad.append((x,'FAULT')); continue
    r=H.reg_read(UC_PPC_REG_4); n+=1
    if r!=exp.get(x,x): bad.append((x,hex(r)))
print('inputs',n,'unexpected',len(bad),bad[:10])
