#!/usr/bin/env python3
"""stub_names.py IMG ADDR... : name the import behind each symbol-stub address of a thin PPC32 Mach-O (stub section reserved1 = indirect-symtab index, reserved2 = stub size). (G, Dec 28)"""
import sys,struct
sys.path.insert(0,'/home/sam/g5logs/proof_ledger/wt/Tools/userspace')
import fn_norm_diff as fnd
d=fnd.thin(sys.argv[1]); u=lambda o,n=4:struct.unpack('>I',d[o:o+n])[0]
assert u(0)==0xfeedface
nc=u(16); off=28; secs=[]; sym=None; dysym=None
for _ in range(nc):
    cmd,cs=u(off),u(off+4)
    if cmd==1:
        ns=u(off+48)
        for k in range(ns):
            o=off+56+k*68; name=d[o:o+16].rstrip(b'\0').decode(); addr=u(o+32); size=u(o+36); flags=u(o+56); r1=u(o+60); r2=u(o+64)
            secs.append((name,addr,size,flags&0xff,r1,r2))
    elif cmd==2: sym=(u(off+8),u(off+12),u(off+16),u(off+20))
    elif cmd==0xb: dysym=(u(off+56),u(off+60))
    off+=cs
symoff,nsyms,stroff,strsize=sym; ind,nind=dysym
def name(i):
    n=u(symoff+i*12); e=d.index(b'\0',stroff+n); return d[stroff+n:e].decode()
for a in sys.argv[2:]:
    a=int(a,16); r=None
    for s in secs:
        if s[3] in (8,) and s[1]<=a<s[1]+s[2] and s[5]:
            k=s[4]+(a-s[1])//s[5]; idx=u(ind+k*4); r=(s[0],name(idx)); break
    print('%x %s'%(a,r))
