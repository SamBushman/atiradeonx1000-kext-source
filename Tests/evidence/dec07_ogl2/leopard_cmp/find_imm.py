import sys,struct
from capstone import *
def slice_ppc(path):
    d=open(path,'rb').read()
    if d[:4]==b'\xca\xfe\xba\xbe':
        n=struct.unpack('>I',d[4:8])[0]
        for i in range(n):
            cpu,sub,off,size,al=struct.unpack('>IIIII',d[8+20*i:28+20*i])
            if cpu==18: return d[off:off+size]
    return d
def text(b):
    ncmds=struct.unpack('>I',b[16:20])[0]; o=28; out=[]
    for _ in range(ncmds):
        cmd,sz=struct.unpack('>II',b[o:o+8])
        if cmd==1:
            name=b[o+8:o+24].rstrip(b'\0'); addr,vsz,foff,fsz=struct.unpack('>IIII',b[o+24:o+40])
            nsec=struct.unpack('>I',b[o+48+0:o+52])[0] if False else None
            # sections
            nsects=struct.unpack('>I',b[o+48:o+52])[0]
            p=o+56
            for s in range(nsects):
                sn=b[p:p+16].rstrip(b'\0'); sa,ss,so=struct.unpack('>III',b[p+32:p+44])
                if sn==b'__text': out.append((sa,b[so:so+ss]))
                p+=68
        o+=sz
    return out
b=slice_ppc(sys.argv[1]); imms=[int(x,0) for x in sys.argv[2:]]
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
for addr,code in text(b):
    for i in md.disasm(code,addr):
        for im in imms:
            sx = im-0x10000 if im>=0x8000 else im
            if i.mnemonic in('cmplwi','cmpwi','li','addi','ori') and (i.op_str.endswith(hex(im)) or i.op_str.endswith(str(sx)) or i.op_str.endswith(str(im))):
                print(hex(i.address),i.mnemonic,i.op_str)
