#!/usr/bin/env python3
"""patch_deref31.py (fork F, Dec 20 late): fixes from H's x143 eval (fam_deref31 run, 100 trials). Applied to fam_deref31.spec/.rows.tsv after gen_deref31.py.
 _LFSStreamChunkListAddChunk d191c = chunkList[0]==0 arm: arg0 list head ptr 50% NULL (D_CL), chunkList[1] a real node 50%.
 _glePipelineProgramTargetExtactor e1d4c/e1d5c = short at +0x4ca ==0 / ==1 / other: D_PP with u16 0x4ca 0..2.
 _gleSetFunctionIDToList b5020 = loopIndex==6 arm (enabled bit 22 in arrayState+0x304) / glType classes: D_AS (random masks, 31 record words +8 from GL type pairs), D_FCTX +0x48dc type pick.
 _glePreEvaluateWithDeriv: decl (3 ints, coefficients*, derivatives*, float u, 12 doubles) sig iiippfdddddddddddd; order pick 0,1,2,3,4,6,-1 for the order==1/==2/loop arms and the degree<2 arm (order<=0); arg5 is FP (not an arg).
 _gleMap1Vertex3fLoad (31/100 normal): stride/order are ints, points (arg5) and mapData (arg6) are dereferenced -> sig iiiiippff, strides 1..4, order 1..4, both pointers real nodes."""
import re
s=open('fam_deref31.spec').read()
def rep(name,body):
    global s
    pat=re.compile(r'(?m)^func %s\n(?:  .*\n)+'%re.escape(name))
    n=len(pat.findall(s)); assert n>=1,name
    s=pat.sub(lambda m: 'func %s\n%s\n'%(name,body.rstrip('\n')),s)
types=[]
types.append('type D_CL 0x40\n  ptr 0x0 D_NODE 50\n  ptr 0x4 D_NODE 50\n  u32 0x8 0 5\n')
rep('_LFSStreamChunkListAddChunk','  arg 0 ptr D_CL\n  arg 1 ptr D_NODE')
types.append('type D_PP 0x600\n  u16 0x4ca 0 2\n  objfill 0 0x4c0\n')
rep('_glePipelineProgramTargetExtactor','  arg 0 pick 0 1 2 3 4 0x1700 0x1701\n  arg 1 ptr D_PP')
rec=''.join('  pick 0x%x 0x14000004 0x14010003 0x14020002 0x14030001 0x14040004 0x14050003 0x14060002 0x140a0001 0x93f80002 0x94000001 0x94050003 0x00010004\n'%(i*0x18+8) for i in range(1,32))
types.append('type D_AS 0x400\n  u32 0x300 0 0xffffffff\n  u32 0x304 0 0xffffffff\n  u8 0x31c 0 1\n'+rec)
types.append('type D_FCTX 0x5000\n  pick 0x48dc 0x1400 0x1401 0x1406 0x140a 0x93f8 0x9400 0x9405 0x1500\n')
rep('_gleSetFunctionIDToList','  arg 0 ptr D_FCTX\n  arg 1 ptr D_AS\n  arg 2 ptr D_NODE')
rep('_gleMap1Vertex3fLoad','  arg 0 pick 0 1 2 3 4 0x1700 0x1701\n  arg 1 pick 0 1 2 3 4 0x1700 0x1701\n  arg 2 pick 0 1 2 3 4 0x1700 0x1701\n  arg 3 pick 1 2 3 4\n  arg 4 pick 1 2 3 4\n  arg 5 ptr D_NODE\n  arg 6 ptr D_NODE')
rep('_glePreEvaluateWithDeriv','  arg 0 pick 0 1 2 3 4 0x1700 0x1701\n  arg 1 pick 0 1 2 3 4 6 0xffffffff\n  arg 2 pick 0 1 2 3 4 0x1700 0x1701\n  arg 3 ptr D_VTX\n  arg 4 ptr D_VTX')
i=s.index('\nfunc ')
s=s[:i]+'\n'+''.join(types)+s[i:]
open('fam_deref31.spec','w').write(s)
t=open('fam_deref31.rows.tsv').read()
t=re.sub(r'(?m)^(_gleMap1Vertex3fLoad\t\w+\t)iiiiiipip',r'\1iiiiippff',t)
t=re.sub(r'(?m)^(_glePreEvaluateWithDeriv\t\w+\t)iiippp',r'\1iiippfdddddddddddd',t)
open('fam_deref31.rows.tsv','w').write(t)
