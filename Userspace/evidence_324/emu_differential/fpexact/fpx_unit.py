# unit test: run each native_fp.txt line through the emulator instruction path (single instruction in unicorn with the `sc` patch) for ops with known encodings
import emurun as e, fpexact, struct
from unicorn import *
from unicorn.ppc_const import *
e.Cfg.fpexact=True
e._init_worker('gld/stock_gld','gld/h7_gld',None)
m=e.MS; uc=m.uc
CODE=0x7a100000; uc.mem_map(CODE,0x1000)
enc={'fadd':(63,21),'fsub':(63,20),'fmul':(63,25),'fdiv':(63,18),'fmadd':(63,29),'fmsub':(63,28),'fnmadd':(63,31),'fnmsub':(63,30),'fsqrt':(63,22),
     'fres':(59,24),'frsqrte':(63,26),'fadds':(59,21),'fsubs':(59,20),'fmuls':(59,25),'fdivs':(59,18),'fmadds':(59,29),'fmsubs':(59,28),'fnmadds':(59,31),'fnmsubs':(59,30),'fsqrts':(59,22)}
ok=bad=0; badl=[]
for l in open('native_fp.txt'):
    p=l.split(); op=p[0]
    if op not in enc: continue
    rm=int(p[1]); fa,fb,fc=[int(x,16) for x in p[2:5]]; res=int(p[6],16)
    opc,xo=enc[op]
    # frD=1, frA=2, frB=3, frC=4 ; harness field mapping: fmul uses (fa,fb)->A,C ; fmadd (fa,fb,fc) = A*C... use the same convention as the model
    if op in('fmul','fmuls'): A,B,C=fa,0,fb
    elif op.startswith(('fmadd','fmsub','fnmadd','fnmsub')): A,B,C=fa,fc,fb
    elif op in('fsqrt','fsqrts','fres','frsqrte'): A,B,C=0,fb,0
    else: A,B,C=fa,fb,0
    w=(opc<<26)|(1<<21)|(2<<16)|(3<<11)|(4<<6)|(xo<<1)
    uc.mem_write(CODE,struct.pack('>I',w))
    # patch like the image scan does
    uc.mem_write(CODE,struct.pack('>I',0x44000002)); m.ctiw[CODE]=('X',op,1,2,3,4)
    for r,v in ((2,A),(3,B),(4,C)): uc.reg_write(e.F_[r], v)
    uc.reg_write(UC_PPC_REG_MSR, 0x2000|0x2000000|0x8000); uc.reg_write(UC_PPC_REG_FPSCR, rm)
    uc.reg_write(e.F_[1], 0)
    try: uc.emu_start(CODE,CODE+4)
    except UcError as ex: pass
    raw=uc.reg_read(e.F_[1]); got=raw if isinstance(raw,int) else struct.unpack('>Q',struct.pack('>d',raw))[0]
    if got==res or (res&0x7ff0000000000000)==0x7ff0000000000000 and (res&0xfffffffffffff) and (got&0x7ff0000000000000)==0x7ff0000000000000 and (got&0xfffffffffffff): ok+=1
    else:
        bad+=1
        if len(badl)<4: badl.append((op,rm,hex(got),hex(res)))
print('emulator single-instruction path vs native: ok',ok,'bad',bad,badl)
