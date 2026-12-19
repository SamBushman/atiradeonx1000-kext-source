import struct,sys
def parse(path):
    d=open(path,'rb').read()
    if struct.unpack('>I',d[:4])[0]==0xcafebabe:
        for i in range(struct.unpack('>I',d[4:8])[0]):
            ct,cs,o,sz,al=struct.unpack('>5I',d[8+20*i:28+20*i])
            if ct==18: d=d[o:o+sz]; break
    secs={}
    ncmds=struct.unpack('>I',d[16:20])[0]; p=28
    for _ in range(ncmds):
        cmd,sz=struct.unpack('>2I',d[p:p+8])
        if cmd==1:
            nsec=struct.unpack('>I',d[p+48:p+52])[0]
            for s in range(nsec):
                q=p+56+68*s; sn=d[q:q+16].rstrip(b'\0').decode(); addr,size,fo=struct.unpack('>3I',d[q+32:q+44]); secs[sn]=(addr,size,fo)
        p+=sz
    def va2fo(a):
        for n,(ad,sz,fo) in secs.items():
            if ad<=a<ad+sz and fo: return fo+a-ad
    def uleb(o):
        r=0;s=0
        while True:
            b=d[o];o+=1;r|=(b&0x7f)<<s;s+=7
            if not b&0x80: return r,o
    def sleb(o):
        r=0;s=0
        while True:
            b=d[o];o+=1;r|=(b&0x7f)<<s;s+=7
            if not b&0x80:
                if b&0x40: r-=1<<s
                return r,o
    def rd(enc,o,base_va):
        if enc==0xff: return None,o
        f=enc&0x0f; a=enc&0x70
        if f==0: v=struct.unpack('>I',d[o:o+4])[0];o+=4
        elif f==3: v=struct.unpack('>I',d[o:o+4])[0];o+=4
        elif f==0xb: v=struct.unpack('>i',d[o:o+4])[0];o+=4
        elif f==1: v,o=uleb(o)
        elif f==9: v,o=sleb(o)
        elif f==2: v=struct.unpack('>H',d[o:o+2])[0];o+=2
        else: raise Exception('enc %x'%enc)
        if a==0x10: v=(v+base_va)&0xffffffff
        return v,o
    ea,es,ef=secs['__eh_frame']
    o=ef; end=ef+es; cies={}; out=[]
    while o<end:
        ln=struct.unpack('>I',d[o:o+4])[0]
        if ln==0: break
        st=o+4; idv=struct.unpack('>I',d[st:st+4])[0]; nxt=st+ln
        va=lambda x: ea+(x-ef)
        if idv==0:
            ver=d[st+4]; q=st+5; aug=b''
            while d[q]: aug+=bytes([d[q]]);q+=1
            q+=1; ca,q=uleb(q); da,q=sleb(q); rr,q=uleb(q) if ver==1 and False else (d[q],q+1)
            fde_enc=0;lsda_enc=0xff
            if aug.startswith(b'z'):
                alen,q=uleb(q); e=q+alen
                for c in aug[1:]:
                    if c==ord('R'): fde_enc=d[q];q+=1
                    elif c==ord('L'): lsda_enc=d[q];q+=1
                    elif c==ord('P'):
                        pe=d[q];q+=1; _,q=rd(pe&0x7f,q,va(q))
                q=e
            cies[o]=(aug,fde_enc,lsda_enc)
        else:
            cie=st-idv
            aug,fe,le=cies[cie]
            q=st+4
            pc,q=rd(fe,q,va(q)); rg,q=rd(fe&0x0f,q,0)
            lsda=None
            if aug.startswith(b'z'):
                alen,q=uleb(q); e=q+alen
                if le!=0xff and alen: lsda,q=rd(le,q,va(q))
                q=e
            out.append((pc,rg,lsda))
        o=nxt
    pads=[]
    for pc,rg,lsda in out:
        if not lsda: continue
        ga,gs,gf=secs['__gcc_except_tab']
        if not(ga<=lsda<ga+gs): continue
        q=va2fo(lsda)
        if q is None: continue
        lpe=d[q];q+=1; lpstart=pc
        if lpe!=0xff: lpstart,q=rd(lpe,q,0)
        tte=d[q];q+=1
        if tte!=0xff: _,q=uleb(q)
        cse=d[q];q+=1; cl,q=uleb(q); cend=q+cl
        recs=[]
        while q<cend:
            s,q=rd(cse&0x0f,q,0); l,q=rd(cse&0x0f,q,0); lp,q=rd(cse&0x0f,q,0); ac,q=uleb(q)
            recs.append((pc+s,l,(lpstart+lp) if lp else 0,ac))
        pads.append((pc,rg,recs))
    return pads
if __name__=='__main__':
    for pc,rg,recs in parse(sys.argv[1]):
        for s,l,lp,ac in recs: print('%x\t%x\t%x\t%x\t%x\t%d'%(pc,pc+rg,s,s+l,lp,ac))
