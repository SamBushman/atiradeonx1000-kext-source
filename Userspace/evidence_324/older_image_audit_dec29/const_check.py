#!/usr/bin/env python3
"""G Dec 29: data-reference value check for function pairs (old image function vs current head function).
Linear forward simulation of integer registers through lis/addis/addi/ori/oris/mr/li/mflr (bdnzl/bcl +4 sets LR = pc+4); every load (lwz lbz lhz lha lfs lfd + x/u forms are skipped)
whose base register is known gets an effective address; the value at that address is read in each image and compared (float loads: bit pattern). Stores / address-forming
addi results are not value-compared. Output per pair: n_loads_resolved, n_unresolved, n_value_mismatch, first mismatch."""
import sys,re,struct
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
from capstone.ppc import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN); md.detail=True
LD={'lwz':4,'lbz':1,'lhz':2,'lha':2,'lfs':4,'lfd':8}
def sim(I,a,n):
    ins=list(md.disasm(bytes(I.mem[a:a+n]),a))
    while ins and ins[-1].mnemonic=='nop': ins.pop()
    reg={}; lr=None; out=[]
    for i in ins:
        m=i.mnemonic; ops=i.op_str
        def R(s): return int(s[1:])
        if m=='bdnzl' or (m in('bcl',) ): lr=i.address+4; continue
        if m=='mflr': 
            rd=R(ops.split(',')[0]); 
            if lr is not None: reg[rd]=lr
            else: reg.pop(rd,None)
            continue
        if m=='li': rd,v=ops.split(', '); reg[R(rd)]=int(v,0)&0xffffffff; continue
        if m=='lis': rd,v=ops.split(', '); reg[R(rd)]=(int(v,0)<<16)&0xffffffff; continue
        if m in('addis','addi','ori','oris'):
            rd,ra,v=ops.split(', '); v=int(v,0)
            if m=='addis': v<<=16
            if m=='oris': v<<=16
            ra_=R(ra) if ra.startswith('r') else None
            base=0 if (m in('addi','addis') and ra=='0') else reg.get(ra_)
            if base is None: reg.pop(R(rd),None)
            else: reg[R(rd)]=(base+v)&0xffffffff if m in('addi','addis') else (base|(v&0xffff if m=='ori' else (v&0xffffffff)))&0xffffffff
            continue
        if m=='mr':
            rd,rs=ops.split(', '); 
            if R(rs) in reg: reg[R(rd)]=reg[R(rs)]
            else: reg.pop(R(rd),None)
            continue
        if m in LD:
            mm=re.match(r'(\w+), (-?0x[0-9a-f]+|-?\d+)\((r\d+)\)',ops)
            if mm:
                rt,d,rb=mm.groups(); d=int(d,0)
                ea=(reg[R(rb)]+d)&0xffffffff if R(rb) in reg else None
                out.append((i.address-a,m,ea))
                if not rt.startswith('f'): reg.pop(R(rt),None)
                continue
        # any other write to a gpr: kill dest (first operand) conservatively
        first=ops.split(',')[0].strip()
        if first.startswith('r') and not m.startswith(('st','cmp','b','mt','tw')): reg.pop(R(first),None)
        if m in('lwzu','lbzu','lhzu','lhau','stwu','stbu','sthu'): 
            mm=re.search(r'\((r\d+)\)',ops)
            if mm: reg.pop(R(mm.group(1)),None)
    return ins,out
def rd(I,ea,sz):
    try: return bytes(I.mem[ea:ea+sz])
    except Exception: return None
import bisect
_SM={}
def symmap(I):
    k=id(I)
    if k not in _SM:
        T=[s for s in I.sects if s[0]=='__text'][0]
        S=sorted((v,n) for n,t,v in I.syms if T[1]<=v<T[1]+T[2])
        _SM[k]=(T[1],T[1]+T[2],[a for a,n in S],S)
    return _SM[k]
def resolve(I,b):
    if len(b)!=4: return ('raw',b)
    v=struct.unpack('>I',b)[0]; lo,hi,A,S=symmap(I)
    if lo<=v<hi:
        j=bisect.bisect_right(A,v)-1
        # any symbol at the same address: take the first non-raw_entry name
        return ('F',S[j][1],v-S[j][0])
    return ('raw',b)
def compare(Io,ao,no,Ih,ah,nh):
    io,lo=sim(Io,ao,no); ih,lh=sim(Ih,ah,nh); ih=ih[:len(io)]; lh=[x for x in lh if x[0]<4*len(io)+0]
    res=dict(n=0,unres=0,mismatch=0,first='')
    if len(lo)!=len(lh): res['first']='load-count %d vs %d'%(len(lo),len(lh)); res['mismatch']=1; return res
    for (po,mo,eo),(ph,mh,eh) in zip(lo,lh):
        if mo!=mh: res['mismatch']+=1; res['first']=res['first'] or 'kind %s vs %s'%(mo,mh); continue
        if eo is None or eh is None: res['unres']+=1; continue
        sz=LD[mo]; vo=rd(Io,eo,sz); vh=rd(Ih,eh,sz)
        if vo is None or vh is None: res['unres']+=1; continue
        res['n']+=1
        if resolve(Io,vo)!=resolve(Ih,vh):
            res['mismatch']+=1
            if not res['first']: res['first']='%s @+%x ea %x/%x: %s vs %s'%(mo,po,eo,eh,vo.hex(),vh.hex())
    return res
if __name__=='__main__':
    pass
