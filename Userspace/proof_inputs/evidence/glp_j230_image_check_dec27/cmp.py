import struct,sys
def load(p):
    d=open(p,'rb').read()
    off=0
    if d[:4]==b'\xca\xfe\xba\xbe':
        n=struct.unpack('>I',d[4:8])[0]
        for i in range(n):
            ct,cs,o,sz,al=struct.unpack('>5I',d[8+20*i:28+20*i])
            if ct==18: off=o;break
    assert d[off:off+4]==b'\xfe\xed\xfa\xce',d[off:off+4]
    ncmds=struct.unpack('>I',d[off+16:off+20])[0]
    p_=off+28; text=None; syms=None; segs=[]
    for _ in range(ncmds):
        cmd,cs=struct.unpack('>II',d[p_:p_+8])
        if cmd==1:
            name=d[p_+8:p_+24].rstrip(b'\0'); vm,vs,fo,fs=struct.unpack('>4I',d[p_+24:p_+40])
            nsec=struct.unpack('>I',d[p_+48:p_+52])[0]
            for s in range(nsec):
                q=p_+56+68*s
                sn=d[q:q+16].rstrip(b'\0'); addr,size,fo2=struct.unpack('>3I',d[q+32:q+44])
                segs.append((sn,addr,size,fo2))
        if cmd==2:
            symoff,nsyms,stroff,strsize=struct.unpack('>4I',d[p_+8:p_+24]); syms=(symoff,nsyms,stroff)
        p_+=cs
    sec=[s for s in segs if s[0]==b'__text'][0]
    out={}
    symoff,nsyms,stroff=syms
    lst=[]
    for i in range(nsyms):
        so,ty,sc,de,val=struct.unpack('>IBBHI',d[off+symoff+12*i:off+symoff+12*i+12])
        nm=d[off+stroff+so:d.index(b'\0',off+stroff+so)].decode('latin1')
        if sec[1]<=val<sec[1]+sec[2] and (ty&0xe)==0xe: lst.append((val,nm))
    lst.sort()
    return d,off,sec,lst
def funcs(p):
    d,off,sec,lst=load(p); r={}
    for i,(a,n) in enumerate(lst):
        e=lst[i+1][0] if i+1<len(lst) else sec[1]+sec[2]
        r[n]=(a,d[off+sec[3]+a-sec[1]:off+sec[3]+e-sec[1]] if False else d[sec[3]+a-sec[1]:sec[3]+e-sec[1]])
    return r
def norm(b,a):
    # mask bl/b displacement: convert to absolute? return words with LI zeroed for opcode 18 (b/bl) 
    o=bytearray(b)
    for i in range(0,len(o)-3,4):
        w=struct.unpack('>I',o[i:i+4])[0]
        if (w>>26)==18 and (w&2)==0:
            w&=0xFC000003; o[i:i+4]=struct.pack('>I',w)
    return bytes(o)
A=funcs('old.dylib');B=funcs('new.dylib')
for n in sys.argv[1:]:
    c=[k for k in A if k==n or k.lstrip('_')==n.lstrip('_')]
    if not c or c[0] not in B: print(n,'NOSYM',c,[k for k in A if n.lstrip('_') in k][:3]); continue
    k=c[0]; a,ba=A[k]; b,bb=B[k]
    print(n,len(ba),len(bb),'RAW-IDENT' if ba==bb else ('IDENT-mod-branchdisp' if norm(ba,a)==norm(bb,b) else 'DIFFER'))
print('---detail')
for n in ['_glpWriteSizeTypePrecision','_glpWriteSizeType','_glpWriteTextureOperand_97be8478']:
    a,ba=A[n];b,bb=B[n]
    na,nb=norm(ba,a),norm(bb,b)
    print(n,hex(a),hex(b))
    for i in range(0,len(na),4):
        if na[i:i+4]!=nb[i:i+4]: print(' +%x %s %s'%(i,na[i:i+4].hex(),nb[i:i+4].hex()))
