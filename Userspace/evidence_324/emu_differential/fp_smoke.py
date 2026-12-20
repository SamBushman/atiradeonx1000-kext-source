import struct
from unicorn import *
from unicorn.ppc_const import *
def run(words, setup=None, fprs=None, vr=False):
    uc=Uc(UC_ARCH_PPC,UC_MODE_PPC32|UC_MODE_BIG_ENDIAN)
    uc.mem_map(0x10000,0x10000); code=b''.join(struct.pack('>I',w) for w in words); uc.mem_write(0x10000,code)
    msr=0x2000|(0x2000000 if vr else 0)
    uc.reg_write(UC_PPC_REG_MSR,msr)
    for k,v in (fprs or {}).items(): uc.reg_write(getattr(__import__('unicorn.ppc_const',fromlist=['x']),'UC_PPC_REG_FPR%d'%k),struct.unpack('>Q',struct.pack('>d',v))[0])
    try: uc.emu_start(0x10000,0x10000+4*len(words))
    except UcError as e: return 'ERR %s'%e
    return uc
def fpr(uc,k): return struct.unpack('>d',struct.pack('>Q',uc.reg_read(getattr(__import__('unicorn.ppc_const',fromlist=['x']),'UC_PPC_REG_FPR%d'%k))))[0]
# fres f1,f2 : opcode 59 xo 24 -> 0xEC201830
u=run([0xEC201830],fprs={2:3.0}); print('fres 3.0',u if isinstance(u,str) else fpr(u,1), 1/3.0)
u=run([0xFC201034],fprs={2:3.0}); print('frsqrte 3.0',u if isinstance(u,str) else fpr(u,1), 3.0**-0.5)
u=run([0xFC20101E],fprs={2:-7.9}); print('fctiwz -7.9',u if isinstance(u,str) else hex(struct.unpack('>Q',struct.pack('>d',fpr(u,1)))[0]))
u=run([0xFC22 <<16 | 0x0000 | (3<<6)|(23<<1) ],fprs={2:-1.0,3:5.0,4:9.0}) # fsel f1,f2,f0,f3? crude
print('fsel',u if isinstance(u,str) else fpr(u,1))
# fmuls / fadds rounding: fadds f1,f2,f3
u=run([0xEC22182A],fprs={2:1e8,3:1.0}); print('fadds',u if isinstance(u,str) else fpr(u,1))
# AltiVec vaddfp v1,v2,v3
u=run([0x1022180A],vr=True); print('vaddfp',u if isinstance(u,str) else 'ok')
u=run([0x7C0004AC],vr=False); print('sync',u if isinstance(u,str) else 'ok')
print('--- redo')
def X(op,frt,fra,frb,frc,xo): return (op<<26)|(frt<<21)|(fra<<16)|(frb<<11)|(frc<<6)|(xo<<1)
for v in (3.0,0.1,7.7,1e-3,123456.0):
    u=run([X(59,1,0,3,0,24)],fprs={3:v}); a=fpr(u,1); print('fres',v,repr(a),repr(float(__import__('numpy').float32(1.0/v))),'err ratio',a*v)
for v in (3.0,0.1,7.7,1e-3):
    u=run([X(63,1,0,3,0,26)],fprs={3:v}); a=fpr(u,1); print('frsqrte',v,repr(a),repr(v**-0.5))
for v in (-7.9,2.5,3.5,1e10,float('nan')):
    u=run([X(63,1,0,3,0,15)],fprs={3:v}); print('fctiwz',v,hex(struct.unpack('>Q',struct.pack('>d',fpr(u,1)))[0]))
for a,b,c in ((-1.0,5.0,9.0),(0.0,5.0,9.0),(float('nan'),5.0,9.0),(-0.0,5.0,9.0)):
    u=run([X(63,1,2,3,4,23)],fprs={2:a,3:b,4:c}); print('fsel',a,fpr(u,1))
u=run([X(63,1,2,3,0,21)],fprs={2:1e300,3:1e300}); print('fadd',fpr(u,1))
u=run([X(59,1,2,3,0,21)],fprs={2:16777216.0,3:1.0}); print('fadds 2^24+1',fpr(u,1))
u=run([X(59,1,2,0,3,25)],fprs={2:1.0000001,3:3.0}); print('fmuls',repr(fpr(u,1)))
u=run([X(63,1,0,3,0,12)],fprs={3:1.0000000001}); print('frsp',repr(fpr(u,1)))
# vector
u=run([0x1022180A],vr=True); print('vaddfp',u if isinstance(u,str) else 'ok')
u=run([0x1022180A],vr=False); print('vaddfp no-VEC',u if isinstance(u,str) else 'ok')
import unicorn; print(unicorn.__version__)
