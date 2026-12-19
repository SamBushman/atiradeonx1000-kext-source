#!/usr/bin/env python3
"""gen_texparam_spec.py DERIVE.json INVALID.json FUNCNAME OUT.spec (fork F Dec 19): fnfuzz graph spec for a TexParameter*v CompExec row from the emulator-derived (pname, target, param) tuples."""
import json,sys
d=json.load(open(sys.argv[1])); inv=json.load(open(sys.argv[2])); fn=sys.argv[3]
o=['# %s directed spec (fork F, Dec 19): list ctx (the DPCTX shape of gleng_graph_spec.txt: list block ctx+0x53e8, size 0x8000 at +0x53fc, item size 0x1c at +0x5400) + texture unit 0 bindings (ctx+0x53d4 = unit; +0x5154/58/5c/60/64 = tex object pointers for cube/3D/rect/2D/1D, state at obj+0x10) outside Begin/End (ctx+0x4a10 short < 0) and no pending error.'%fn,
'# One func alternative per accepted pname (22 enum arms of _glTexParameter{I,F}_Exec, decoded from the dispatch tree), a generic invalid-pname alternative (default arms of the tree), an inside-Begin/error-flag alternative and a bad-target alternative. Param values per pname are the emulator-derived greedy cover (derive.py); expected leader coverage in README.md.',
'type TOBJ 0x600','type DPT 0x1000','type DPH 0x8000','  u32 0x10 0 0','  ptr 0x14 DPT','  set 0x18 0x400']
def ctx(name,b,e):
    o.extend(['type %s 0x7700'%name,'  ptr 0x53e8 DPH','  set 0x53fc 0x8000','  set 0x5400 0x1c','  set 0x4a10 %s'%b,'  %s'%e,'  set 0x53d4 0']+['  ptr 0x%x TOBJ'%a for a in (0x5154,0x5158,0x515c,0x5160,0x5164)])
ctx('CTXN','0xffff0000','set 0x7574 0'); ctx('CTXB','0','pick 0x7574 0 0x502')
def alt(i,ctxn,tg,pn,P):
    o.append('type PA%d 0x40'%i)
    for k in range(4):
        vs=sorted(set(p[k] for p in P),key=lambda x:int(x,16))
        o.append('  pick 0x%x %s'%(4*k,' '.join(vs)) if len(vs)>1 else '  set 0x%x %s'%(4*k,vs[0]))
    o.extend(['func '+fn,'  arg 0 ptr %s'%ctxn,'  arg 1 pick %s'%' '.join(tg),'  arg 2 pick %s'%' '.join(pn),'  arg 3 ptr PA%d'%i])
i=0
for pn,tuples in d.items():
    tg=sorted(set(t[0] for t in tuples),key=lambda x:int(x,16)); P=[t[1:] for t in tuples]; alt(i,'CTXN',tg,[pn],P); i+=1
alt(i,'CTXN',['0xde1','0x806f'],['0x%x'%v for v in inv],[['0x2601','0','0','0'],['0','0','0','0']]); i+=1
alt(i,'CTXB',['0xde1'],['0x2800','0x2801'],[['0x2601','0','0','0']]); i+=1
alt(i,'CTXN',['0','0x1234','0x84f6','0xffffffff'],['0x2800','0x2802'],[['0x2601','0','0','0']])
open(sys.argv[4],'w').write('\n'.join(o)+'\n')
