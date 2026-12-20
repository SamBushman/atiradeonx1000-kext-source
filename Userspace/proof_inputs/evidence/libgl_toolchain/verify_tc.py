import struct,sys
def ppc(path):
    d=open(path,'rb').read()
    if d[:4]==b'\xca\xfe\xba\xbe':
        n=struct.unpack('>I',d[4:8])[0]
        for i in range(n):
            ct,cs,off,sz,al=struct.unpack('>5I',d[8+20*i:28+20*i])
            if ct==18: return d[off:off+sz]
    return d
def segs(d):
    ncmds=struct.unpack('>I',d[16:20])[0]; o=28; out=[]
    for _ in range(ncmds):
        c,s=struct.unpack('>2I',d[o:o+8])
        if c==1:
            nm=d[o+8:o+24].rstrip(b'\0'); va,vs,fo,fs=struct.unpack('>4I',d[o+24:o+40]); out.append((nm,va,fo,fs))
        o+=s
    return out
st=ppc(sys.argv[1]); hd=ppc(sys.argv[2])
sg=segs(st)
def stockbytes(a,n):
    for nm,va,fo,fs in sg:
        if nm==b'__TEXT' and va<=a<va+fs: return st[fo+a-va:fo+a-va+n]
for nm,a,n,ha in (('restf26',0x92f27b4c,36,0x1ff70),('savef26',0x92f27fc0,8,0x1ff20),('savef28',0x92f27fc8,24,0x1ff28)):
    b=stockbytes(a,n)
    hs=[ (nm2,va,fo) for nm2,va,fo,fs in segs(hd) if nm2==b'__TEXT']
    va,fo=hs[0][1],hs[0][2]
    hb=hd[fo+ha-va:fo+ha-va+n]
    print(nm,b==hb,b.hex()[:40], 'occurrences in head:',hd.count(b))
