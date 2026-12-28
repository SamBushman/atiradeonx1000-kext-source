#!/usr/bin/env python3
"""Find every PIC load/addi of a GLEngine __nl_symbol_ptr/__data/__const slot whose content is a text address, in the stock image.
Linear const-propagation per function (bcl 20,31,+4; mflr rN sets rN=pic).  usage: pic_loads.py IMG OUT.tsv   (fork G Dec 28)"""
import sys,re,struct,bisect
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
I=e.Img(sys.argv[1],0); md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
T=[s for s in I.sects if s[0]=='__text'][0]; lo,sz=T[1],T[2]
ins={}
for p in range(lo,lo+sz,4):
    for i in md.disasm(bytes(I.mem[p:p+4]),p): ins[p]=i
def w(a): return struct.unpack('>I',bytes(I.mem[a:a+4]))[0]
datasec=[s for s in I.sects if s[0] in('__nl_symbol_ptr','__data','__const','__la_symbol_ptr','__bss','__common')]
def indata(a): return any(s[1]<=a<s[1]+s[2] for s in datasec)
L={}
for l in open('/home/sam/g5logs/proof_ledger/wt/Userspace/PROOF_LEDGER.tsv'):
    p=l.split('\t')
    if p[0]=='GLEngine' and p[2].startswith('0x'): L[int(p[2],16)]=p[1]
FA=sorted(L)
def fn(a):
    k=bisect.bisect_right(FA,a)-1; return L[FA[k]] if k>=0 else '?'
R=re.compile(r'\br(\d+)\b')
out=[]; C={}
prev=None
for p in range(lo,lo+sz,4):
    i=ins.get(p)
    if i is None: C={}; continue
    m=i.mnemonic; ops=i.op_str
    if p in L: C={}
    if m in('bcl','bl','bdnzl') and ops.split(',')[-1].strip()==hex(p+4):
        prev=p; continue
    if m=='mflr' and prev is not None and p-prev<=24:
        C[int(R.findall(ops)[0])]=prev+4; prev=None; continue
    rs=[int(x) for x in R.findall(ops)]
    mm=re.match(r'(r\d+), (r\d+|0), (-?\w+)$',ops.replace(' ',' ')) if m in('addis','addi') else None
    if m in('addis','addi') and len(rs)>=1:
        parts=[x.strip() for x in ops.split(',')]
        d=int(parts[0][1:]); b=parts[1]; v=int(parts[2],0)
        bn=int(b[1:]) if b!='0' else None
        if m=='addis':
            if bn is not None and bn in C: C[d]=C[bn]+((v&0xffff)<<16 if v>=0 else (v<<16)); 
            elif bn is None: C[d]=(v&0xffff)<<16
            else: C.pop(d,None)
        else:
            if bn is not None and bn in C:
                a=(C[bn]+v)&0xffffffff; C[d]=a
                if indata(a): out.append((p,fn(p),'addi',a,w(a) if a<lo+sz+0x400000 else 0,d))
            elif bn is None: C[d]=v&0xffffffff
            else: C.pop(d,None)
        continue
    if m in('lwz','lwzu') and len(rs)>=2:
        mo=re.match(r'r(\d+), (-?\w+)\(r(\d+)\)',ops)
        if mo:
            d=int(mo.group(1)); off=int(mo.group(2),0); b=int(mo.group(3))
            if b in C:
                a=(C[b]+off)&0xffffffff
                if indata(a): out.append((p,fn(p),'lwz',a,w(a),d))
            C.pop(d,None)
        continue
    # any other def of a tracked reg kills it (dest is first reg for most ops)
    if rs and not m.startswith(('st','cmp','b','mt')): C.pop(rs[0],None)
    if m.startswith('bl') or m=='bctrl':
        for r in (0,2,3,4,5,6,7,8,9,10,11,12): C.pop(r,None)
with open(sys.argv[2],'w') as f:
    for p,fnm,k,a,v,d in out: f.write('%x\t%s\t%s\t%x\t%x\t%s\tr%d\n'%(p,fnm,k,a,v,L.get(v,'-'),d))
print(len(out),'pic data refs')
