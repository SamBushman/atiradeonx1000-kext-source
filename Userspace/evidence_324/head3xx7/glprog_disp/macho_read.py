import struct
def load(p):
    d=open(p,'rb').read(); off=0
    if d[:4]==b'\xca\xfe\xba\xbe':
        n=struct.unpack('>I',d[4:8])[0]
        for i in range(n):
            ct,cs,o,sz,al=struct.unpack('>5I',d[8+20*i:28+20*i])
            if ct==18: off=o;break
    d=d[off:]
    magic,ct,cs,ft,nc,sc,fl=struct.unpack('>7I',d[:28]); segs=[]; q=28
    for _ in range(nc):
        c,sz=struct.unpack('>2I',d[q:q+8])
        if c==1:
            nm=d[q+8:q+24].rstrip(b'\0');vm,vs,fo,fs=struct.unpack('>4I',d[q+24:q+40]);segs.append((nm,vm,vs,fo,fs))
        q+=sz
    return d,segs
def rd(img,addr,n=4):
    d,segs=img
    for nm,vm,vs,fo,fs in segs:
        if vm<=addr<vm+vs and addr-vm<fs: return d[fo+addr-vm:fo+addr-vm+n]
    return None
