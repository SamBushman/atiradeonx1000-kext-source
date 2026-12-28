#!/usr/bin/env python3
"""G Dec 28: spec46b = spec46 header + fixed ctx variants + func blocks for the 9 rows that failed in j408. usage gen46b.py OUT"""
import sys,re
S=open('/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/retype216_dec28/spec46.spec').read().split('\n')
hdr=[]
for l in S:
    if l.startswith('func '): break
    hdr.append(l)
# copy CX_CTXA/B with fnrec* -> fnq and the fixes
def variant(name,new):
    i=[k for k,l in enumerate(hdr) if l.startswith('type %s '%name)][0]
    j=i+1
    while j<len(hdr) and hdr[j].startswith('  '): j+=1
    body=hdr[i+1:j]; out=['type %s 0x5600'%new]
    q=0
    for l in body:
        m=re.match(r'  (fnrec\w*) (0x[0-9a-f]+)',l)
        if m: out.append('  fnq %s %d %s'%(m.group(2),q,'1' if m.group(1)=='fnrec1' else '0 1')); q+=1
        else: out.append(l)
    out+=['  ptr 0x468c ACCST','  ptr 0x5580 RPB','  padd 0x4854 0x5580 0x300']
    return out
extra=['type ACCST 0x80','  randfill 0 0x80 0x40000000','  pick 0x44 1 2 3',
       'type RPB 0x800','  randfill 0 0x800 0x40000000',
       'type MAPB 0x400','  randfill 0 0x400 0x40000000']
extra+=variant('CX_CTXA','CX_CTXAq')+variant('CX_CTXB','CX_CTXBq')
P='pick 0 1 2 3 4 0x1700 0x1701'
out=hdr+extra
def fb(name,ctxs,args):
    for c in ctxs:
        out.append('func '+name); out.append('  arg 0 ptr '+c)
        for k,a in enumerate(args,1): out.append('  arg %d %s'%(k,a))
Q=['CX_CTXAq','CX_CTXBq']
fb('_glAccum_CompExec',Q,['pick 0x100 0x101 0x102 0x103 0x104 0x105 0','pick 0 1 2 3 4 0x1700 0x1701'][:1]+[])
fb('_glColor3d_CompExec',Q,[P,P,P])
fb('_glMapVertexAttrib1fARB_CompExec',Q,['int 0 17','pick 1 2 3 4','pick 0 1 2','pick 0 1 2','int 0 12','int 0 12','ptr MAPB'])
fb('_glRasterPos2d_CompExec',Q,[P,P])
fb('_glRasterPos3d_CompExec',Q,[P,P,P])
open(sys.argv[1],'w').write('\n'.join(out)+'\n')
