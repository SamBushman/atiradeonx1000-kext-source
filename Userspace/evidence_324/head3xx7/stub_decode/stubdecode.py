#!/usr/bin/env python3
"""stubdecode.py IMAGE [IMAGE...] : per-instruction decode of dyld_stub_binding_helper (the 12-word stub at the start of __text after the header) with exact PowerPC semantics,
absolute effective addresses (16-bit displacements sign-extended), the lazy-pointer initial values and the __dyld slot. Self-contained (own Mach-O/fat parser)."""
import sys,struct,collections
def load(p):
    d=open(p,'rb').read(); off=0
    if d[:4]==b'\xca\xfe\xba\xbe':
        n=struct.unpack('>I',d[4:8])[0]
        for i in range(n):
            ct,cs,o,sz,al=struct.unpack('>5I',d[8+20*i:28+20*i])
            if ct==18: off=o;break
    d=d[off:]; nc=struct.unpack('>I',d[16:20])[0]; q=28; segs=[];secs=[]
    for _ in range(nc):
        c,sz=struct.unpack('>2I',d[q:q+8])
        if c==1:
            vm,vs,fo,fs=struct.unpack('>4I',d[q+24:q+40]);segs.append((vm,vs,fo,fs))
            ns=struct.unpack('>I',d[q+48:q+52])[0]; s=q+56
            for k in range(ns):
                nm=d[s:s+16].rstrip(b'\0').decode();a,z,fo2=struct.unpack('>3I',d[s+32:s+44]);secs.append((nm,a,z,fo2)); s+=68
        q+=sz
    return d,segs,secs
def rd(img,a,n=4):
    d,segs,_=img
    for vm,vs,fo,fs in segs:
        if vm<=a<vm+vs and a-vm+n<=fs: return d[fo+a-vm:fo+a-vm+n]
    return None
def sx(v): return v-0x10000 if v&0x8000 else v
PERT=None
args=sys.argv[1:]
if '--perturb' in args:
    i=args.index('--perturb'); k,dl=args[i+1].split(':'); PERT=(int(k),int(dl)); del args[i:i+2]
for p in args:
    img=load(p); text=[s for s in img[2] if s[0]=='__text'][0]; a0=text[1]
    # the stub is the first function: find it as the common value of the __la_symbol_ptr entries
    la=[s for s in img[2] if s[0]=='__la_symbol_ptr'][0]
    vals=collections.Counter(struct.unpack('>I',img[0][la[3]+4*i:la[3]+4*i+4])[0] for i in range(la[2]//4))
    h,cnt=vals.most_common(1)[0]
    print('== %s: lazy pointers %d, all equal to %#x (%d); stub at %#x'%(p,la[2]//4,h,cnt,h))
    regs={};lr=None;ea={}
    for k in range(12):
        a=h+4*k; w=struct.unpack('>I',rd(img,a))[0]
        if PERT and PERT[0]==k: w=(w&0xffff0000)|((w+PERT[1])&0xffff)   # negative control: alter this word's 16-bit field
        op=w>>26; t=''
        if w==0x7c0802a6: t='mfspr r0,lr'; regs['r0']=lr
        elif w==0x429f0005: t='bcl 20,31,+4 (lr=%#x)'%(a+4); lr=a+4
        elif w==0x7d8802a6: t='mfspr r12,lr'; regs['r12']=lr
        elif w==0x7c0803a6: t='mtspr lr,r0'
        elif w==0x7d806378: t='or r0,r12,r12'; regs['r0']=regs['r12']
        elif op==15 and (w>>21)&31==12 and (w>>16)&31==12: t='addis r12,r12,%#x'%(w&0xffff); regs['r12']=(regs['r12']+((w&0xffff)<<16))&0xffffffff
        elif op==32 and (w>>21)&31==12 and (w>>16)&31==12:
            d=sx(w&0xffff);e=(regs['r12']+d)&0xffffffff; t='lwz r12,%d(r12) -> EA %#x (disp %#06x = %d, base %#x)'%(d,e,w&0xffff,d,regs['r12']); ea[k]=e; regs['r12']=('MEM',e)
        elif w==0x7d8903a6: t='mtspr ctr,r12  (ctr = *(%#x))'%regs['r12'][1]
        elif w==0x7c0c0378: t='or r12,r0,r0'; regs['r12']=regs['r0']
        elif w==0x4e800420: t='bctr  (r12 = *(%#x); r11 untouched)'%ea[10]
        else: t='?? UNDECODED'
        print('  %05x %08x  %s'%(a,w,t))
    for k,e in sorted(ea.items()):
        wd=rd(img,e); print('  EA %#x : file word %s'%(e,wd.hex() if wd else 'beyond file'))
