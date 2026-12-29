#!/usr/bin/env python3
"""tblcall.py (fork H, Dec 29): independent dispatch-table consumer scan. usage: tblcall.py IMG
Pass 1: every `lwz rX,0x4680|0x4684(rB)` (table pointer loads from ctx).  Pass 2: following instructions (window 40 instructions, stops only at an unconditional b / blr / bctr, tracking rX and mr copies) that load `lwz rY,disp(rX)`; then whether rY is moved to CTR (mtctr rY) within 9 instructions = an indirect call/branch THROUGH A TABLE SLOT.  Prints every such site with disp and whether disp is one of the 9 audited slots."""
import sys,re
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
IMG=sys.argv[1]
I=e.Img(IMG,0); m=bytes(I.mem); md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
T=[s for s in I.sects if s[0]=='__text'][0]; lo,sz=T[1],T[2]
ins={}
for p in range(lo,lo+sz,4):
    for i in md.disasm(m[p:p+4],p): ins[p]=i
SLOTS={1340:'Viewport',28:'BlendFunc',1832:'BlendEquationSeparateEXT',668:'MapGrid1f',664:'MapGrid1d',676:'MapGrid2f',2340:'ActiveStencilFace',2136:'DisableVertexAttribARB',2068:'GetVertexAttribPointervARB'}
LW=re.compile(r'^(r\d+), (-?(?:0x)?[0-9a-fA-F]+)\((r\d+)\)$')
def disp(s):
    s=s.strip(); return int(s,16) if s.lower().startswith(('0x','-0x')) else int(s)
ptr=[]; 
for p,i in sorted(ins.items()):
    if i.mnemonic in ('lwz','lwzu'):
        mm=LW.match(i.op_str)
        if mm and disp(mm.group(2)) in (0x4680,0x4684): ptr.append((p,mm.group(1),disp(mm.group(2))))
print('table-pointer loads from ctx 0x4680/0x4684:',len(ptr))
hits=[]; nload=0
for p,rx,d0 in ptr:
    tracked={rx}; q=p+4
    for k in range(40):
        i=ins.get(q)
        if i is None: break
        mn=i.mnemonic
        if mn.startswith(('b','sc')) and not mn.startswith(('bl' ,)) and mn not in ('bctr','blr'):
            if mn in ('b',): break
        if mn in ('blr','bctr','b'): break
        ops=[x.strip() for x in i.op_str.split(',')] if i.op_str else []
        if mn in ('lwz','lwzu') :
            mm=LW.match(i.op_str)
            if mm:
                rd,ds,rb=mm.group(1),disp(mm.group(2)),mm.group(3)
                if rb in tracked:
                    nload+=1
                    # does rd go to CTR soon?
                    r=rd; call=None
                    for j in range(1,10):
                        ij=ins.get(q+4*j)
                        if ij is None: break
                        if ij.mnemonic=='mtctr' and ij.op_str.strip()==r: call=q+4*j; break
                        if ij.mnemonic in ('mr','or') and ij.op_str.split(',')[1].strip()==r and ij.mnemonic=='mr': r=ij.op_str.split(',')[0].strip()
                    hits.append((p,q,ds,call))
                    if rd in tracked and rd!=rb: tracked.discard(rd)
                    elif rd!=rb: pass
                elif rd in tracked: tracked.discard(rd)
        elif mn=='mr' and ops[1] in tracked: tracked.add(ops[0])
        elif ops and ops[0] in tracked and mn not in ('cmpwi','cmplwi','cmpw','cmplw','stw','stb','sth','stwu') : tracked.discard(ops[0]) if not (mn=='mr') else None
        if mn=='bl' and False: break
        q+=4
print('slot loads through table pointer:',nload)
ctr=[h for h in hits if h[3]]
print('of which followed by mtctr (indirect call/branch through a slot):',len(ctr))
for p,q,ds,call in hits:
    if ds in SLOTS or ds-4 in SLOTS or call:
        print('  ptrload %x  slotload %x disp %d %s  mtctr@%s' % (p,q,ds,SLOTS.get(ds,SLOTS.get(ds-4,'')+'+4' if ds-4 in SLOTS else '') ,('%x'%call) if call else '-'))
