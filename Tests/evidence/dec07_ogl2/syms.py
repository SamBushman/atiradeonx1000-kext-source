import struct,sys
def syms(p):
    d=open(p,'rb').read()
    ncmds,=struct.unpack('>I',d[16:20]); o=28; out=[]
    for _ in range(ncmds):
        c,sz=struct.unpack('>II',d[o:o+8])
        if c==2:
            so,ns,sto,sts=struct.unpack('>IIII',d[o+8:o+24])
            for i in range(ns):
                nx,t,sec,desc,val=struct.unpack('>IBBHI',d[so+12*i:so+12*i+12])
                nm=d[sto+nx:d.index(b'\0',sto+nx)].decode('latin1')
                out.append((nm,t,sec,val))
        o+=sz
    return out
if __name__=='__main__':
    for n,t,s,v in syms(sys.argv[1]): print(n,t&0xe,s,hex(v))
