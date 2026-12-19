import sys; sys.path.insert(0,'/home/sam/atiradeonx1000-kext-source/Tools/userspace')
import machoutil, capstone, struct
def dis(path, addr, size, nm=None):
    m=machoutil.load(path)
    md=capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32|capstone.CS_MODE_BIG_ENDIAN)
    code=m.read(addr,size)
    syms={s['value']:s['name'] for s in m.syms if s['value']}
    for i in md.disasm(code,addr):
        t=''
        if i.mnemonic in('bl','b') and i.op_str.startswith('0x'):
            a=int(i.op_str,16); t='   ; '+syms.get(a,'')
        print('%x: %s %s%s'%(i.address,i.mnemonic,i.op_str,t))
if __name__=='__main__': dis(sys.argv[1],int(sys.argv[2],16),int(sys.argv[3],16))
