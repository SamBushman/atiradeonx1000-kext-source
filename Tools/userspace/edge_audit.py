#!/usr/bin/env python3
"""fork H edge audit (Dec 18): for every VERIFIED-DIFFERENTIAL row, disassemble the stock function (capstone PPC BE) and count conditional returns (bclr with a condition: beqlr/bnelr/...), conditional branches (bc) and block-ending conditional bcctr. Block coverage cannot show whether a conditional-return edge was taken; this lists the rows at risk."""
import struct,sys,re,collections,os
from capstone import *
B={'GLEngine':'/home/sam/gleng/GLEngine','libGLProgrammability':'/home/sam/Desktop/atiradeonx1000-stock-backup-2026-10-06/Libraries/libGLProgrammability.dylib',
 'GLDriver':'/home/sam/Desktop/atiradeonx1000-stock-backup-2026-10-06/ATIRadeonX1000GLDriver.bundle/Contents/MacOS/ATIRadeonX1000GLDriver',
 'VA':'/home/sam/Desktop/atiradeonx1000-stock-backup-2026-10-06/ATIRadeonX1000VADriver.bundle/Contents/MacOS/ATIRadeonX1000VADriver',
 'GA':'/home/sam/Desktop/atiradeonx1000-stock-backup-2026-10-06/ATIRadeonX1000GA.plugin/Contents/MacOS/ATIRadeonX1000GA'}
def segs(path):
    d=open(path,'rb').read(); off=0
    if d[:4]==b'\xca\xfe\xba\xbe':
        n=struct.unpack('>I',d[4:8])[0]
        for i in range(n):
            ct,cs,o,sz,al=struct.unpack('>5I',d[8+20*i:28+20*i])
            if ct==18: off=o; break
    assert struct.unpack('>I',d[off:off+4])[0]==0xfeedface
    nc=struct.unpack('>I',d[off+16:off+20])[0]; p=off+28; out=[]
    for _ in range(nc):
        cmd,sz=struct.unpack('>II',d[p:p+8])
        if cmd==1:
            nm=d[p+8:p+24].rstrip(b'\0').decode(); vm,vs,fo,fs=struct.unpack('>4I',d[p+24:p+40]); out.append((vm,vs,off+fo,fs,nm))
        p+=sz
    return d,out
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
res=[]
rows=[l.rstrip('\n').split('\t') for l in open(sys.argv[1]) if not l.startswith('#')]
cache={}
for r in rows:
    c,fn,addr,size,state=r[0],r[1],r[2],r[3],r[5]
    if state!='VERIFIED-DIFFERENTIAL': continue
    if c not in cache:
        try: cache[c]=segs(B[c])
        except Exception as e: cache[c]=None; print('no binary',c,e,file=sys.stderr)
    if not cache[c]: continue
    d,sg=cache[c]
    try: a=int(addr,16); sz=int(size)
    except: continue
    code=None
    for vm,vs,fo,fs,nm in sg:
        if vm<=a<vm+vs and a+sz<=vm+vs: code=d[fo+(a-vm):fo+(a-vm)+sz]; break
    if code is None: res.append((c,fn,addr,'NOADDR',0,0,0)); continue
    cr=bc=n=0
    for i in md.disasm(code,a):
        n+=1; m=i.mnemonic
        if m.endswith('lr') and m not in('blr',) and m.startswith('b'): cr+=1
        elif m in('bclr','bclrl'): cr+=1
        elif m.startswith('b') and m not in('b','bl','blr','blrl','bctr','bctrl','bla','ba') and not m.endswith('ctr') and not m.endswith('ctrl') and not m.endswith('lrl') and not m.endswith('lr'): bc+=1
    res.append((c,fn,addr,'OK',n,cr,bc))
out=open(sys.argv[2],'w'); out.write('#corpus\tfunction\tstock_addr\tstatus\tinsns\tcond_returns\tcond_branches\n')
for x in res: out.write('\t'.join(map(str,x))+'\n')
t=collections.Counter()
for x in res:
    t[(x[0],x[3])]+=1
    if x[3]=='OK' and x[5]>0: t[(x[0],'with_cond_return')]+=1
    if x[3]=='OK' and x[6]>0: t[(x[0],'with_cond_branch')]+=1
for k in sorted(t): print(k,t[k])
