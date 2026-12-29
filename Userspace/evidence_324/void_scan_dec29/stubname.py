import sys,struct
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
def stubname(I,a):
    ins=list(md.disasm(bytes(I.mem[a:a+24]),a))
    try:
        hi=[i for i in ins if i.mnemonic=='addis'][0]; lw=[i for i in ins if i.mnemonic=='lwzu'][0]
        h=int(hi.op_str.split(',')[2],0); off=int(lw.op_str.split(',')[1].split('(')[0],0)
        ptr=(a+8+(h<<16)+off)&0xffffffff
        d=dict(I.stubslots); return d.get(ptr,'ptr %x'%ptr)
    except Exception as x: return 'not-a-stub (%s)'%x
if __name__=='__main__':
    I=e.Img(sys.argv[1],0)
    for a in sys.argv[2:]: print('%s %s'%(a,stubname(I,int(a,16))))
