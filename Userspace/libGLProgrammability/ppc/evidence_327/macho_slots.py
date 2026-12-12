import struct,sys
def parse(path):
    d=open(path,'rb').read()
    # may be fat? assume thin
    magic=struct.unpack('>I',d[:4])[0]
    off=0
    if magic==0xcafebabe:
        n=struct.unpack('>I',d[4:8])[0]
        for i in range(n):
            cpu,sub,o,sz,al=struct.unpack('>5I',d[8+20*i:28+20*i])
            if cpu==18: off=o
        d=d[off:]
    nc,sz=struct.unpack('>II',d[16:24]); p=28
    segs=[];secs=[];dys=None
    for _ in range(nc):
        cmd,cs=struct.unpack('>II',d[p:p+8])
        if cmd==1:
            name=d[p+8:p+24].rstrip(b'\0').decode(); vmaddr,vmsize,fo,fs,mp,ip,ns,fl=struct.unpack('>8I',d[p+24:p+56])
            segs.append((name,vmaddr,vmsize,fo,fs))
            q=p+56
            for _ in range(ns):
                sn=d[q:q+16].rstrip(b'\0').decode(); sg=d[q+16:q+32].rstrip(b'\0').decode()
                a,s,o,al,ro,nr,fl,r1,r2=struct.unpack('>9I',d[q+32:q+68]); secs.append((sg,sn,a,s,o,ro,nr,fl,r1)); q+=68
        if cmd==0xb: dys=struct.unpack('>20I',d[p+8:p+88])
        p+=cs
    return d,segs,secs,dys
def v2o(segs,a):
    for n,va,vs,fo,fs in segs:
        if va<=a<va+vs: return fo+a-va
for tag,path in (('stock','stock.dylib'),('k325','k325.dylib')):
    d,segs,secs,dys=parse(path)
    print('=====',tag,[(s[0],hex(s[1]),hex(s[2])) for s in segs])
    for s in secs:
        if s[1] in('__dyld','__nl_symbol_ptr','__la_symbol_ptr'):
            print(s[1],hex(s[2]),hex(s[3]),'fileoff',hex(s[4]))
    dysd=dict(zip('ilocalsym nlocalsym iextdefsym nextdefsym iundefsym nundefsym tocoff ntoc modtaboff nmodtab extrefsymoff nextrefsyms indirectsymoff nindirectsyms extreloff nextrel locreloff nlocrel'.split(),dys))
    first_w=[s for s in segs if s[0]=='__DATA'][0]
    print('first writable seg vmaddr',hex(first_w[1]),'first seg vmaddr',hex(segs[0][1]))
    relocs=[]
    for i in range(dysd['nlocrel']):
        a,b=struct.unpack('>II',d[dysd['locreloff']+8*i:dysd['locreloff']+8*i+8])
        relocs.append((a,b))
    print('nlocrel',len(relocs),'first',[(hex(a),hex(b)) for a,b in relocs[:3]])
    nl=[s for s in secs if s[1]=='__nl_symbol_ptr'][0]; dy=[s for s in secs if s[1]=='__dyld'][0]
    rs=set(a for a,b in relocs)
    for base_name,base in (('seg0',segs[0][1]),('data',first_w[1])):
        hit=[hex(x) for x in sorted(rs) if base+x in (nl[2],nl[2]+4,nl[2]+8,dy[2],dy[2]+4)]
        print('reloc hits on __dyld/nl slot0-2 assuming base',base_name,hit)
    print('__dyld contents',d[dy[4]:dy[4]+8].hex())
    print('nl first 4 words',[hex(struct.unpack('>I',d[nl[4]+4*i:nl[4]+4*i+4])[0]) for i in range(4)])
    ind=[struct.unpack('>I',d[dysd['indirectsymoff']+4*(nl[8]+i):dysd['indirectsymoff']+4*(nl[8]+i)+4])[0] for i in range(4)]
    print('indirect for nl[0..3]',[hex(x) for x in ind])
    print('nl count',nl[3]//4,'ext relocs',dysd['nextrel'])
print('######## nl-range reloc coverage')
for tag,path in (('stock','stock.dylib'),('k325','k325.dylib')):
    d,segs,secs,dys=parse(path)
    dysd=dict(zip('ilocalsym nlocalsym iextdefsym nextdefsym iundefsym nundefsym tocoff ntoc modtaboff nmodtab extrefsymoff nextrefsyms indirectsymoff nindirectsyms extreloff nextrel locreloff nlocrel'.split(),dys))
    first_w=[s for s in segs if s[0]=='__DATA'][0]
    nl=[s for s in secs if s[1]=='__nl_symbol_ptr'][0]
    relocs=[struct.unpack('>II',d[dysd['locreloff']+8*i:dysd['locreloff']+8*i+8]) for i in range(dysd['nlocrel'])]
    # r_address relative to first writable segment? test both
    for bn,base in (('seg0',segs[0][1]),('data',first_w[1])):
        inn=[a for a,b in relocs if nl[2]<=base+a<nl[2]+nl[3]]
        print(tag,bn,'relocs inside nl range:',len(inn))
    nonzero=0; withreloc=0
    rs0=set(a+segs[0][1] for a,b in relocs); rsd=set(a+first_w[1] for a,b in relocs)
    for i in range(nl[3]//4):
        v=struct.unpack('>I',d[nl[4]+4*i:nl[4]+4*i+4])[0]; a=nl[2]+4*i
        ind=struct.unpack('>I',d[dysd['indirectsymoff']+4*(nl[8]+i):dysd['indirectsymoff']+4*(nl[8]+i)+4])[0]
        if ind==0x80000000 and v: nonzero+=1
    print(tag,'LOCAL slots with nonzero value',nonzero,'; relocs total',len(relocs))
    # are there relocs at slot addrs under either base
    print(tag,'slot0 addr',hex(nl[2]),'reloc at slot1/2/3 (data base):',[ (nl[2]+4*i-first_w[1]) in set(a for a,b in relocs) for i in (1,2,3)])
