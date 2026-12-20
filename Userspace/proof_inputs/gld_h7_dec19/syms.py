import struct,sys
def syms(p):
    b=open(p,'rb').read()
    if b[:4]==b'\xca\xfe\xba\xbe':
        n=struct.unpack('>I',b[4:8])[0]
        for i in range(n):
            cpu,_,off,sz,_=struct.unpack('>5I',b[8+20*i:28+20*i])
            if cpu==18: b=b[off:off+sz];break
    nc=struct.unpack('>I',b[16:20])[0]; o=28; out={}
    for _ in range(nc):
        c,sz=struct.unpack('>II',b[o:o+8])
        if c==2:
            so,ns,sto,sts=struct.unpack('>4I',b[o+8:o+24])
            for k in range(ns):
                s,t,sc,d,v=struct.unpack('>IBBhI',b[so+12*k:so+12*k+12])
                nm=b[sto+s:b.index(b'\0',sto+s)].decode()
                out[nm]=v
        o+=sz
    return out
if __name__=='__main__':
    s=syms(sys.argv[1]); print(len(s))
    names=[l.strip() for l in open('gnames.txt')]
    miss=[n for n in names if n not in s and '_'+n not in s]; print('missing',len(miss),miss[:3])
    print([ (k,hex(v)) for k,v in s.items() if 'IrRet__opcodeInfo' in k])
