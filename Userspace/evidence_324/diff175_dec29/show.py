import sys,struct
exec(open('d175.py').read().split("NE={}")[0])
from capstone import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
def d(w,a):
    x=list(md.disasm(struct.pack('>I',w),a)); return (x[0].mnemonic+' '+x[0].op_str) if x else '.long %08x'%w
for name in sys.argv[1:]:
    q=[x for x in st if x[1]==name][0]; sa,ss,ha,hs=int(q[2],16),int(q[3]),int(q[4],16),int(q[5])
    sw=list(S.words(sa,ss)); hw=list(H.words(ha,hs))
    while sw and sw[-1]==NOP: sw.pop()
    while hw and hw[-1]==NOP: hw.pop()
    print('==',name,hex(sa),hex(ha),q[6])
    for i,(a,b) in enumerate(zip(sw,hw)):
        print(' %2d %s %-34s | %-34s'%(i,' ' if a==b else '*',d(a,sa+4*i),d(b,ha+4*i)))
