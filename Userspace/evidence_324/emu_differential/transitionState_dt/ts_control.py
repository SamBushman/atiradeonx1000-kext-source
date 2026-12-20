"""Shifted-layout stock-vs-stock control for R300VMachineAssembler__transitionState (Fork G, Dec 20).
Machine S2 = stock at its normal base (table 0x12998 bytes before image end, data beyond = unmapped);
Machine C  = stock COPY at another base whose mapping is cut so the table sits 0x9ea8 bytes before the end (the rebuilt image's distance).
Same bytes, same inputs. OOB trials must flip outcome, in-range (arg1 0..4) trials must stay equal."""
import emurun as e, struct, collections, sys
from unicorn import *
e.Cfg.floatargs=True; e.Cfg.nancanon=True; e.Cfg.listctx=True
e._init_worker('gld/stock_gld','gld/h7_gld',None)
an,cs=e.read_ledger('one2.tsv'); c=cs[0]; cid,name,saddr,roff,size,pc,rc=c
TAB=0x19a570+0x50000-0x3f08
endC=e.SLIDE['C']+e.MC.img.end; endCp=(endC+0xfff)&~0xfff; sl=e.SLIDE['C']
tabA_un=TAB; tabB_un=TAB+0x64     # unslid image addresses of the two tables (stock)
raw=bytes(e.MC.uc.mem_read(sl+tabA_un,200))
L_un=endCp-sl-0x9ea8               # new table A location: 0x9ea8 bytes before the end of the mapping (the rebuilt layout's distance)
e.MC.uc.mem_write(sl+L_un,raw)
for va,(dat,vs) in list(e.MC.data0.items()):   # run_one restores the data segments from this pristine copy every trial: put the moved tables in it
    if va<=L_un<va+len(dat):
        d=bytearray(dat); d[L_un-va:L_un-va+200]=raw; e.MC.data0[va]=(bytes(d),vs); print('moved tables recorded in data0 segment at %x'%va); break
else: print('WARNING: moved tables not in a restored data segment')
base=0x19a570
def patch_pair(addr_hi, new_addr_un):
    delta=new_addr_un-base; hi=((delta+0x8000)>>16)&0xffff; lo=delta-(((delta+0x8000)>>16)<<16)
    ih=struct.unpack('>I',bytes(e.MC.uc.mem_read(sl+addr_hi,4)))[0]; il=struct.unpack('>I',bytes(e.MC.uc.mem_read(sl+addr_hi+4,4)))[0]
    assert ih>>26==15 and il>>26==14, (hex(ih),hex(il))
    e.MC.uc.mem_write(sl+addr_hi,struct.pack('>II',(ih&0xffff0000)|hi,(il&0xffff0000)|(lo&0xffff)))
import os
if not os.environ.get('NOPATCH'): patch_pair(0x19a58c,L_un); patch_pair(0x19a5a0,L_un+0x64)
print('stock copy at %x: tables moved to %x (end of mapping %x); code pairs at 0x19a58c / 0x19a5a0 re-pointed (only change)'%(sl,sl+L_un,endCp))
def run(m,fn,t,patch=None,state=None):
    seed=(0x9e3779b1*(t+1)+cid*7919)&0xffffffff
    if patch is not None:
        e.Cfg._qv=[0]*16; r=e.build_trial(c,seed); wb=struct.pack('>%dI'%(e.Cfg.arena//4),*r[0]); w,ia,da,sa,pre,_=r[:6] if len(r)>=6 else (None,)*6
        pre=list(r[4]); pre[1]=patch; ia=list(r[1]); ia[1]=patch
        if state is not None: wb=wb[:0x101c]+struct.pack('>I',state)+wb[0x1020:]
        e._BT=((cid,seed),(r[0],ia,r[2],r[3],pre,wb,list(e.Cfg._qv)))
    return e.run_one(m,fn,c,t,seed,0,0)
res=collections.Counter(); rows=[]; flips=[]
for t in (14,15,16,23,39,84,112,119,127):
    a=run(e.MS2,e.SLIDE['S']+saddr,t); b=run(e.MC,e.SLIDE['C']+saddr,t)
    rows.append((t,'OOB',a['status'],b['status'],a['dg']==b['dg'])); res['OOB flip' if (a['status']!=b['status'] or a['dg']!=b['dg']) else 'OOB same']+=1
for t in range(20):
    for v in (0,1,2,3,4):
      for stt in (0,1,2,3,4):
        a=run(e.MS2,e.SLIDE['S']+saddr,t,v,stt); b=run(e.MC,e.SLIDE['C']+saddr,t,v,stt)
        res['in-range status-flip' if a['status']!=b['status'] else ('in-range digest-diff' if a['dg']!=b['dg'] else 'in-range same')]+=1
        if a['status']!=b['status'] and len(flips)<4: flips.append((t,v,stt,a['status'],b['status'],hex(e.MS2.faddr or 0),hex(e.MC.faddr or 0)))
for r in rows: print('t%d %s stock-normal st=%d | stock-copy-shifted st=%d digest-equal=%s'%r)
print(dict(res))

print(flips)

if os.environ.get('DBG') if False else False: pass
