#!/usr/bin/env python3
"""gen_fudo.py: FudoPs__vslot69_shouldFlattenIf (stock 12c134, 424 bytes) graph spec generator (fork F, Dec 19).
ifHeader: +0xc flags (0x800), +0x134 then block, +0x138 else block. Block: +0xd0 successor vector {+4 count,+8 -> array of nodes (vtable +0x28 query)}, +0xd4 predecessor vector (vtable +0x24 query),
DList at +0x90 (first node at +0x98, sentinel at +0x9c): the K list nodes live INSIDE the block (stride 0x10 from +0xa0, +8 = next via `self`, last next = sentinel +0x9c, so DList__count/hasKillTexture/hasInstWithQuery28 terminate).
node k: +0 vtable (NVT: +0x28 query), +0x14 flags (bit0), +0x88 -> info {+8 == 0x77 = kill texture}. optionSource (arg2) +0x64c == 3 -> early return 1."""
import sys
def block(name,n,succ=1,sq=1,pred=1,pq=1,flag=None,kill=None,q28=0):
    o=['type %s_SO 0x20'%name,'  ptr 0x0 SUCVT%d'%sq,'type %s_SA 0x10'%name,'  ptr 0x0 %s_SO'%name,'type %s_SV 0x20'%name,'  set 0x0 1','  set 0x4 %d'%succ,'  ptr 0x8 %s_SA'%name,
       'type %s_PO 0x20'%name,'  ptr 0x0 PREDVT%d'%pq,'type %s_PA 0x10'%name,'  ptr 0x0 %s_PO'%name,'type %s_PV 0x20'%name,'  set 0x0 1','  set 0x4 1','  ptr 0x8 %s_PA'%name]
    o+=['type %s_NVT 0x100'%name,'  fnq 0x28 %d %d'%(NVT[0],q28)]
    o+=['type KINFO 0x20','  set 0x8 0x77'] if name.endswith('T') and 0 else []
    o+=['type %s 0x400'%name,'  ptr 0xd0 %s_SV'%name,'  ptr 0xd4 %s_PV'%name]
    if n==0: o.append('  self 0x98 0x9c')
    else:
        o.append('  self 0x98 0xa0')
        for k in range(n):
            o.append('  self 0x%x 0x%x'%(0xa8+0x10*k,(0xa0+0x10*(k+1)) if k<n-1 else 0x9c))
            if flag is not None and k==flag[0]:
                o.append('  ptr 0x%x %s_NVT'%(0xa0+0x10*k,name)); o.append('  set 0x%x 1'%(0xa0+0x10*k+0x14))
                if kill: o.append('  ptr 0x%x KINFO'%(0xa0+0x10*k+0x88))
    return o
NVT=[2]
def gen():
    out=['# FudoPs__vslot69_shouldFlattenIf (stock 12c134) directed spec (fork F, Dec 19); see gen_fudo.py header for the object model (list nodes embedded in the block, ring closed with `self`). rz mode, ret i.',
         'type SUCVT1 0x100','  fnq 0x28 0 1','type SUCVT0 0x100','  fnq 0x28 4 0','type PREDVT1 0x100','  fnq 0x24 1 1','type PREDVT0 0x100','  fnq 0x24 5 0','type KINFO 0x20','  set 0x8 0x77',
         'type OPT3 0x800','  set 0x64c 3','type OPT0 0x800']
    cases=[ # name, nt, ne, flags, option, kw
     ('k1',0,0,0,'OPT0',{}),('k2',0,0,0,'OPT3',{}),('k3',3,2,0x800,'OPT0',{}),('k4',3,2,0,'OPT0',{}),
     ('k5',3,2,0,'OPT0',dict(tflag=(1,0,1))),   # then block: node1 flagged + query28=1 -> return 0
     ('k6',3,2,0,'OPT0',dict(eflag=(0,0,1))),   # else block flagged + query28=1
     ('k7',3,2,0,'OPT0',dict(tflag=(1,0,0),eflag=(0,0,0))),   # flagged but query28 = 0 (continue)
     ('k8',3,2,0x800,'OPT0',dict(tflag=(2,1,0))),   # kill texture in then
     ('k9',3,2,0x800,'OPT0',dict(eflag=(1,1,0))),   # kill texture in else
     ('k10',8,1,0,'OPT0',{}),('k11',1,8,0x800,'OPT0',{}),
     ('k13',0,0,0,'OPT0',dict(succ=2)),('k14',0,0,0,'OPT0',dict(sq=0)),('k15',0,0,0,'OPT0',dict(pq=0)),('k16',0,0,0,'OPT0',dict(esq=0)),('k17',0,0,0,'OPT0',dict(epq=0))]
    funcs=[]
    for name,nt,ne,fl,opt,kw in cases:
        T=name.upper()+'T'; E=name.upper()+'E'
        tf=kw.get('tflag'); ef=kw.get('eflag')
        NVT[0]=2
        out+=block(T,nt,succ=kw.get('succ',1),sq=kw.get('sq',1),pq=kw.get('pq',1),flag=(tf[0],) if tf else None,kill=bool(tf and tf[1]),q28=tf[2] if tf else 0)
        NVT[0]=3
        out+=block(E,ne,sq=kw.get('esq',1),pq=kw.get('epq',1),flag=(ef[0],) if ef else None,kill=bool(ef and ef[1]),q28=ef[2] if ef else 0)
        out+=['type %s_IF 0x200'%name.upper(),'  set 0xc 0x%x'%fl,'  ptr 0x134 %s'%T,'  ptr 0x138 %s'%E]
        funcs+=['func FudoPs__vslot69_shouldFlattenIf','  arg 0 pick 0','  arg 1 ptr %s_IF'%name.upper(),'  arg 2 ptr %s'%opt]
    return '\n'.join(out+funcs)+'\n'
open('fr_fudo_shouldflattenif.spec','w').write(gen())
