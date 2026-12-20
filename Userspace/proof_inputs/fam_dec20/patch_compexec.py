#!/usr/bin/env python3
"""patch_compexec.py (fork F, Dec 20): Rotated/Rotatef _CompExec branch on y,z (or x,z / x,y) == (double)*(float*)(ctx+0x20) (the 'zero' reference) and on x<zero. CX_CTXA/B fill ctx+0x20 with rand, so the equality arms (7 of 31 blocks, x138) never ran. Adds CX_CTXZ (ctx+0x20 = 0.0f) alternatives for those rows so the axis-aligned arms are reachable with the harness's 3/16 zero-valued FP args."""
import re
s=open('fam_gleng_compexec.spec').read()
m=re.search(r'type CX_CTXA 0x5600\n(?:  .*\n)+',s); a=m.group(0)
z=a.replace('CX_CTXA','CX_CTXZ').replace('  rand 0x20\n','  set 0x20 0\n'); assert z!=a.replace('CX_CTXA','CX_CTXZ')
s=s.replace(a,a+z,1)
for n in ('_glRotated_CompExec','_glRotatef_CompExec'):
    s=s.rstrip('\n')+'\nfunc %s\n  arg 0 ptr CX_CTXZ\n'%n
open('fam_gleng_compexec.spec','w').write(s)
