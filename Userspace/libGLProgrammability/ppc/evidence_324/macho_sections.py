import struct,sys
def parse(fn):
    d=open(fn,'rb').read()
    magic,=struct.unpack('>I',d[:4]); assert magic==0xfeedface
    ncmds,=struct.unpack('>I',d[16:20]); off=28; secs=[]; syms=None
    for _ in range(ncmds):
        cmd,sz=struct.unpack('>II',d[off:off+8])
        if cmd==1:
            name=d[off+8:off+24].rstrip(b'\0').decode(); vm,vs,fo,fs,mp,ip,nsec,fl=struct.unpack('>8I',d[off+24:off+56]); o=off+56
            for i in range(nsec):
                sn=d[o:o+16].rstrip(b'\0').decode(); sg=d[o+16:o+32].rstrip(b'\0').decode(); addr,size,foff,al=struct.unpack('>4I',d[o+32:o+48]); secs.append((sg,sn,addr,size,foff,al)); o+=68
        elif cmd==2:
            symoff,nsyms,stroff,strsize=struct.unpack('>4I',d[off+8:off+24]); syms=(symoff,nsyms,stroff)
        off+=sz
    sl=[]
    so,ns,sto=syms
    for i in range(ns):
        n_strx,n_type,n_sect,n_desc,n_value=struct.unpack('>IBBhI',d[so+12*i:so+12*i+12])
        e=d.index(b'\0',sto+n_strx); sl.append((d[sto+n_strx:e].decode(errors='replace'),n_type,n_sect,n_value))
    return d,secs,sl
if __name__=='__main__':
    a=parse(sys.argv[1]); b=parse(sys.argv[2])
    print('sections v15:'); 
    for s in a[1]: print(' ',s)
    print('sections v17:')
    for s in b[1]: print(' ',s)
