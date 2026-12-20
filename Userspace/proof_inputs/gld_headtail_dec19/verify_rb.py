#!/usr/bin/env python3
"""verify_rb.py: emulator (stock GLDriver, unicorn) coverage of gld_readbackTextureLevel (stock 31340..31888) over the variants of fr_gld_readback_{A,B}.spec. Expect union 337/338 (3178c = nop padding)."""
import os,sys,importlib
sys.path.insert(0,'.')
import gen_rb as G
import emu_cov_gld as E
lo=0x31340;n=0x548;allall=set()
for tag,vs,cmd in (('a',G.A,'solver_run_x.sh x ctx'),('b',G.B,'FNFUZZ_STUBFN=1a0f0=1a7d0:0 solver_run_x.sh x ctx')):
    os.environ['EMU_CMD']=cmd; importlib.reload(E)
    for k,v in enumerate(vs):
        r,ret,cov=E.run(G.gen([v],tag),lo,'v%s%d'%(tag,k)); c=set(a for a in cov if lo<=a<lo+n); allall|=c; print(tag,k,ret,len(c),len(allall))
print('union',len(allall),'of',n//4,'missed',[hex(a) for a in range(lo,lo+n,4) if a not in allall])
