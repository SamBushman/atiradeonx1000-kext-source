import struct,sys
def load(p):
    d=open(p,'rb').read()
    if d[:4]==b'\xca\xfe\xba\xbe':
        n=struct.unpack('>I',d[4:8])[0]
        for i in range(n):
            ct,cs,off,sz,al=struct.unpack('>IIIII',d[8+20*i:28+20*i])
            if ct==18: d=d[off:off+sz]; break
    ncmds=struct.unpack('>I',d[16:20])[0]; o=28; S={}
    for _ in range(ncmds):
        cmd,cs=struct.unpack('>II',d[o:o+8])
        if cmd==1:
            ns=struct.unpack('>I',d[o+48:o+52])[0]; so=o+56
            for k in range(ns):
                sn=d[so:so+16].rstrip(b'\0').decode()
                addr,size,offs=struct.unpack('>III',d[so+32:so+44]); S[sn]=(addr,size,offs); so+=68
        o+=cs
    return d,S
def uleb(b,i):
    r=0;s=0
    while True:
        c=b[i];i+=1;r|=(c&0x7f)<<s;s+=7
        if not c&0x80:return r,i
def sleb(b,i):
    r=0;s=0
    while True:
        c=b[i];i+=1;r|=(c&0x7f)<<s;s+=7
        if not c&0x80:
            if c&0x40:r-=1<<s
            return r,i
def readenc(b,i,enc,base):
    if enc==0xff:return None,i
    f=enc&0x0f
    if f==0:v=struct.unpack('>I',b[i:i+4])[0];i+=4
    elif f==1:v,i=uleb(b,i)
    elif f==3:v=struct.unpack('>I',b[i:i+4])[0];i+=4
    elif f==4:v=struct.unpack('>Q',b[i:i+8])[0];i+=8
    elif f==9:v,i=sleb(b,i)
    elif f==0xb:v=struct.unpack('>i',b[i:i+4])[0];i+=4
    elif f==2:v=struct.unpack('>H',b[i:i+2])[0];i+=2
    else: raise Exception('enc %x'%enc)
    return v,i
def fdes(d,S):
    a,sz,off=S['__eh_frame']; b=d[off:off+sz]; i=0; cies={}; out=[]
    while i+4<=len(b):
        ln=struct.unpack('>I',b[i:i+4])[0]
        if ln==0:break
        st=i+4; cid=struct.unpack('>I',b[st:st+4])[0]
        if cid==0:
            p=st+4; ver=b[p];p+=1
            e=b.index(b'\0',p);aug=b[p:e].decode();p=e+1
            ca,p=uleb(b,p);da,p=sleb(b,p);ra,p=uleb(b,p) if ver!=0 else (b[p],p+1)
            fe=0;le=0xff;pe=0xff
            if aug.startswith('z'):
                al,p=uleb(b,p);q=p
                for ch in aug[1:]:
                    if ch=='R':fe=b[q];q+=1
                    elif ch=='L':le=b[q];q+=1
                    elif ch=='P':
                        pe=b[q];q+=1;_,q=readenc(b,q,pe,0)
            cies[i]=(aug,fe,le)
        else:
            cp=st-cid; aug,fe,le=cies[cp]; p=st+4
            pc,p=readenc(b,p,fe,0); 
            rng,p=readenc(b,p,fe&0x0f,0)
            if (fe&0x70)==0x10: pc=(pc+a+st+4)&0xffffffff
            lsda=None
            if aug.startswith('z'):
                al,p=uleb(b,p);q=p
                if le!=0xff and 'L' in aug:
                    lv,q=readenc(b,q,le,0)
                    if lv: lsda=(lv+a+p+0 if False else lv)
                    lpos=a+p
                    if lv is not None and (le&0x70)==0x10: lsda=(lv+lpos)&0xffffffff
                    elif lv is not None: lsda=lv
            out.append((pc,rng,lsda,le))
        i+=4+ln
    return out
def calltable(d,S,lsda):
    # find file offset of lsda vmaddr
    for n,(a,sz,off) in S.items():
        if a<=lsda<a+sz and sz>0: base=off+(lsda-a); break
    b=d;i=base
    lps=b[i];i+=1; lpstart=None
    if lps!=0xff: lpstart,i=readenc(b,i,lps,0)
    tte=b[i];i+=1
    if tte!=0xff: tto,i=uleb(b,i)
    cse=b[i];i+=1; csl,i=uleb(b,i); end=i+csl; rows=[]
    while i<end:
        st,i=readenc(b,i,cse,0);ln,i=readenc(b,i,cse,0);lp,i=readenc(b,i,cse,0);ac,i=uleb(b,i)
        rows.append((st,ln,lp,ac))
    return lpstart,rows
if __name__=='__main__':
    p=sys.argv[1]; lo=int(sys.argv[2],16); hi=int(sys.argv[3],16)
    d,S=load(p)
    for pc,rng,lsda,le in fdes(d,S):
        if lo<=pc<hi or pc<=lo<pc+rng:
            print('FDE pc=%x len=%x lsda=%s lpenc=%x'%(pc,rng,lsda and hex(lsda),le))
            if lsda:
                lps,rows=calltable(d,S,lsda); print(' lpstart',lps)
                for st,ln,lp,ac in rows: print('  call [%x,%x) pad=%s action=%d'%(pc+st,pc+st+ln,hex(pc+lp) if lp else 0,ac))
