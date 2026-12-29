#!/usr/bin/env python3
# H (Dec 28): the 4 relative jump tables of stock _glePPUpdateProgram (table address = bctr+4, entry = signed offset from table address). usage: H_ppup_tables.py <H_verify_dead_block_ppup.py's dir> STOCK_GLENGINE_FAT
import struct,sys,os
src=open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'H_verify_dead_block_ppup.py')).read().split('for lo,hi in')[0]
exec(src)
def rd(a): return struct.unpack('>i',s[to+(a-ta):to+(a-ta)+4])[0]
D={0x25cf8,0x25f08,0x25f1c}
for T,n in ((0x25bb4,17),(0x25c48,7),(0x25d80,6),(0x25e98,6)):
    t=[(T+rd(T+4*k))&0xffffffff for k in range(n)]
    print(hex(T),n,[hex(x) for x in t],'dead-block targets:',[hex(x) for x in t if x in D])
