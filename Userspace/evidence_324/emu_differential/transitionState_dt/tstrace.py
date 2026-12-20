import emurun as e, sys
from unicorn import *
from unicorn.ppc_const import *
e.Cfg.floatargs=True; e.Cfg.nancanon=True; e.Cfg.listctx=True
e.Cfg.fills3=False
e._init_worker('gld/stock_gld','gld/h7_gld',None)
an,cs=e.read_ledger('one2.tsv'); c=[x for x in cs if x[1]=='R300VMachineAssembler__transitionState'][0]
cid,name,saddr,roff,size,pc,rc=c
print(c)
def tr(m,fn,t,fill=0):
    last=[]
    def h(uc,a,s,u): last.append(a); del last[:-6]
    uc=m.uc; hh=uc.hook_add(UC_HOOK_CODE,h)
    def um(uc,acc,addr,sz,val,ud): m._pcs=(list(last),acc,addr)
    h2=uc.hook_add(UC_HOOK_MEM_READ_UNMAPPED|UC_HOOK_MEM_WRITE_UNMAPPED|UC_HOOK_MEM_FETCH_UNMAPPED,um)
    m._pcs=None
    seed=(0x9e3779b1*(t+1)+cid*7919)&0xffffffff
    r=e.run_one(m,fn,c,t,seed,0,fill)
    uc.hook_del(hh); uc.hook_del(h2)
    return r,m._pcs
for t in map(int,sys.argv[1:]):
    for lab,m,fn in (('S',e.MS,e.SLIDE['S']+saddr),('R',e.MR,e.SLIDE['R']+roff)):
        r,p=tr(m,fn,t)
        base=e.SLIDE[lab]
        print('t%d %s st=%d args=%s dg=%08x'%(t,lab,r['status'],[hex(x) for x in r['args'][:5]],r['dg']), 'fault:', None if not p else ([hex(x-base) for x in p[0]],p[1],hex(p[2])))
