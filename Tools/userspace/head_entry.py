import sys,struct,re
sys.argv=['x','/dev/null','/dev/null']
exec(open('edge_audit.py').read().split("md=Cs")[0])
def symtab(path):
    d=open(path,'rb').read(); off=0
    nc=struct.unpack('>I',d[16:20])[0]; p=28; res={}
    for _ in range(nc):
        cmd,sz=struct.unpack('>II',d[p:p+8])
        if cmd==2:
            so,ns,sto,strs=struct.unpack('>4I',d[p+8:p+24])
            for i in range(ns):
                n_strx,n_type,n_sect,n_desc,n_value=struct.unpack('>IBBHI',d[so+12*i:so+12*i+12])
                if n_type&0x0e==0x0e and n_sect:
                    nm=d[sto+n_strx:d.index(b'\0',sto+n_strx)].decode(errors='replace'); res.setdefault(nm,n_value)
        p+=sz
    return d,res
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
def first(d,sg,a,n=16):
    for vm,vs,fo,fs,nm in sg:
        if vm<=a<vm+vs: return list(md.disasm(d[fo+a-vm:fo+a-vm+4*n],a))
    return []
