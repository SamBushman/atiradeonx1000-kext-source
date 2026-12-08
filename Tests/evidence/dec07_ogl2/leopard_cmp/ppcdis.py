import sys
exec(open('/var/home/sam/g5logs/final_eval/dec07/ogl2/find_imm.py').read().split("b=slice_ppc")[0])
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN); md.skipdata=True
b=slice_ppc(sys.argv[1]); lo=int(sys.argv[2],0); hi=int(sys.argv[3],0)
for addr,code in text(b):
    for i in md.disasm(code,addr):
        if lo<=i.address<hi: print(hex(i.address),i.mnemonic,i.op_str)
