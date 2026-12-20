#!/usr/bin/env python3
"""reqtobase.py (G, Dec 20): run _gleReqToBase (pure function, r3=internalformat -> r3=base format) from the STOCK GLEngine and the head3xx7 GLEngine under unicorn PPC32 BE
for every internalformat 0..0x1ffff plus 0x7fffffff-family probes; list the inputs where the two images disagree.  Documented deviation (OpenGL2 #16, commits 6baeda3f/82f193f6):
the GL_SRGB* family 0x8c40..0x8c4b is accepted and mapped to RGB/RGBA/L/LA base format; every other input must be unchanged.  usage: run from ~/g5logs/g181/h7"""
import sys,struct
from unicorn import *
from unicorn.ppc_const import *
sys.path.insert(0,'.')
def seg(path):
    b=open(path,'rb').read(); n=struct.unpack('>I',b[16:20])[0]; o=28; S=[]
    for _ in range(n):
        cmd,sz=struct.unpack('>II',b[o:o+8])
        if cmd==1:
            va,vs,fo,fs=struct.unpack('>IIII',b[o+24:o+40]); S.append((va,vs,fo,fs))
        o+=sz
    return b,S
def mk(path):
    b,S=seg(path); uc=Uc(UC_ARCH_PPC,UC_MODE_PPC32|UC_MODE_BIG_ENDIAN)
    for va,vs,fo,fs in S:
        if vs==0: continue
        a=va&~0xfff; e=(va+vs+0xfff)&~0xfff
        try: uc.mem_map(a,e-a)
        except UcError: pass
        uc.mem_write(va,b[fo:fo+fs])
    uc.mem_map(0x40000000,0x10000); uc.reg_write(UC_PPC_REG_MSR,0x2000|0x8000)
    return uc
def call(uc,addr,x):
    uc.reg_write(UC_PPC_REG_1,0x4000f000); uc.reg_write(UC_PPC_REG_3,x); uc.reg_write(UC_PPC_REG_LR,0xdead0000)
    try: uc.emu_start(addr,0xdead0000,0,2000)
    except UcError as e: return 'FAULT'
    return uc.reg_read(UC_PPC_REG_3)
S=mk('img/stock_gleng'); H=mk('img/h7_gleng'); sa=int(sys.argv[1],16); ha=int(sys.argv[2],16)
vals=list(range(0,0x20000))+[0x7fffffff,0x80000000,0xffffffff,0x8c3f,0x8c4c,0x10000,0x18c40,0x80008c40]
diff=[]
for x in vals:
    a=call(S,sa,x); b=call(H,ha,x)
    if a!=b: diff.append((x,a,b))
print('inputs tested',len(vals),'differing',len(diff))
for x,a,b in diff: print('%#x stock=%s h7=%s'%(x,a if a=='FAULT' else hex(a),b if b=='FAULT' else hex(b)))
