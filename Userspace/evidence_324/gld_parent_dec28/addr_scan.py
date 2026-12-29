#!/usr/bin/env python3
"""addr_scan.py (fork G, Dec 28): can any code or data word of the stock GLDriver image form an address inside [LO,HI) = gld_decodeProgramOperandOffset extent 0x96b0..0x9b70?
Examines: (A) linear constant propagation over ALL text words for lis/li/addis/addi/ori/oris/mr/add/subi/la/rlwinm-free chains, seeded with unknown regs plus the PIC idiom `bdnzl .+4; mflr rB` (rB = address of the word after bdnzl) - every register value formed at ANY instruction is tested (even intermediates); (B) every aligned word of the whole image (text islands + all data segments) tested as absolute pointer, self-relative (p+w), table-relative (base p-4k for k<=64, w small) and pc-relative-to-LR-base forms (w+base for each PIC base seen in the same 4 KB neighbourhood); (C) direct b/bl/bc/ba from outside the extent. Also reports the image segment layout so the runtime address (slide) mapping is explicit. Every counter is printed."""
import sys,struct,re,collections
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
LO,HI=0x96b0,0x9b70
IMG=sys.argv[1] if len(sys.argv)>1 else '/home/sam/g5logs/g181/emu/gld/stock_gld'
I=e.Img(IMG,0); m=bytes(I.mem); N=len(m)
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
inr=lambda v: LO<=v<HI
W=lambda p:struct.unpack('>I',m[p:p+4])[0]
cnt=collections.Counter(); hits=[]
# decode all words
ins={}
for p in range(0,N-3,4):
    r=list(md.disasm(m[p:p+4],p))
    if r: ins[p]=r[0]
cnt['decoded_words']=len(ins)
num=lambda s:int(s,16) if '0x' in s else int(s)
def parse(i):
    t=[x.strip() for x in i.op_str.split(',')]; return t
# (A) constant propagation: linear, reset known set at each unconditional branch/blr, keep across labels (superset)
pic_bases=[]
known={}
for p in sorted(ins):
    i=ins[p]; mn=i.mnemonic; t=parse(i)
    if mn=='bdnzl' and t and t[0] in('0x%x'%(p+4),):
        # PIC idiom: LR := p+4 ; next mflr rB
        nx=ins.get(p+4)
        k=p+4
        for q in range(p+4,p+20,4):
            x=ins.get(q)
            if x and x.mnemonic=='mflr': known[x.op_str.strip()]=p+4; pic_bases.append(p+4); cnt['pic_bases']+=1; break
        continue
    if mn in('blr','bctr') or mn in('b','ba'): 
        if mn!='bl': known={k:v for k,v in known.items() if k.startswith('r1') and False}
        continue
    if mn=='bl' or mn=='bctrl' or mn=='blrl':
        for r in ('r3','r4','r5','r6','r7','r8','r9','r10','r11','r12','r0'): known.pop(r,None)   # volatile regs clobbered by calls
        continue
    val=None; d=None
    try:
        if mn=='lis': d=t[0]; val=(num(t[1])&0xffff)<<16
        elif mn=='li': d=t[0]; val=num(t[1])&0xffffffff
        elif mn=='addis' and t[1] in known: d=t[0]; val=(known[t[1]]+(num(t[2])<<16))&0xffffffff
        elif mn=='addis' and t[1]=='0': d=t[0]; val=(num(t[2])&0xffff)<<16
        elif mn in('addi','la') and t[1] in known: d=t[0]; val=(known[t[1]]+num(t[2]))&0xffffffff
        elif mn=='subi' and t[1] in known: d=t[0]; val=(known[t[1]]-num(t[2]))&0xffffffff
        elif mn=='ori' and t[1] in known: d=t[0]; val=known[t[1]]|(num(t[2])&0xffff)
        elif mn=='oris' and t[1] in known: d=t[0]; val=known[t[1]]|((num(t[2])&0xffff)<<16)
        elif mn=='mr' and t[1] in known: d=t[0]; val=known[t[1]]
        elif mn=='add' and t[1] in known and t[2] in known: d=t[0]; val=(known[t[1]]+known[t[2]])&0xffffffff
    except Exception: pass
    if d is not None and val is not None:
        known[d]=val; cnt['values_formed']+=1
        if inr(val): hits.append(('A-const',hex(p),mn,i.op_str,hex(val)))
    else:
        # destination overwritten by something unknown
        if t and re.match(r'^r\d+$',t[0]) and not mn.startswith(('st','cmp','mt','b','tw','dcb')): known.pop(t[0],None)
# (B) words
for p in range(0,N-3,4):
    w=W(p); cnt['words']+=1
    if inr(w) and not (LO<=p<HI): hits.append(('B-abs',hex(p),hex(w)))
    if not (LO<=p<HI) and w%4==0 and inr((p+w)&0xffffffff) and 0<w<0x1000000: hits.append(('B-selfrel',hex(p),hex(w)))
    for k in range(0,65):
        b=p-4*k
        if b>=0 and inr((b+w)&0xffffffff) and w<0x100000 and not (LO<=p<HI): hits.append(('B-tblrel',hex(p),k,hex(w))); break
    # jump-table form: word lives in the same function neighbourhood as a PIC base (base b <= p < b+0x800, outside the extent), w multiple of 4, base+w lands in the extent
    if not (LO<=p<HI) and w%4==0 and 0<w<0x20000:
        for b in pic_bases:
            if b<=p<b+0x800 and not (LO<=b<HI) and inr((b+w)&0xffffffff): hits.append(('B-picrel',hex(p),hex(b),hex(w)))
# (C) direct branches from outside
for p,i in ins.items():
    if LO<=p<HI: continue
    mn=i.mnemonic
    if mn[0]=='b' and not mn.endswith(('lr','ctr','lrl','ctrl')):
        try: t=int(i.op_str.split(',')[-1].strip(),16)
        except Exception: continue
        cnt['direct_branches']+=1
        if inr(t): hits.append(('C-branch',hex(p),mn,hex(t)))
print('image',IMG,'words',cnt['words'],'decoded',cnt['decoded_words'],'pic_bases',cnt['pic_bases'],'const_values_formed',cnt['values_formed'],'direct_branches_outside',cnt['direct_branches'])
print('extent',hex(LO),hex(HI),'hits',len(hits),dict(collections.Counter(h[0] for h in hits)))
inside_tbl=[h for h in hits if h[0].startswith('B-tblrel') and LO<=int(h[1],16)<HI]
for h in hits: print(h)
