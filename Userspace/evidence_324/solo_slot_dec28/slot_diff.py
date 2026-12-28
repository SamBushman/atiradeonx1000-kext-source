#!/usr/bin/env python3
"""G Dec 28: offline analysis of solo_slot_gdb.sh output. usage: slot_diff.py DIR CASE   (DIR = solo_slot_TAG_SIDE, CASE = gld_drawPixelsAtRasterPos | vsDisassemble)
1) validation: onerun status/digest per fill; 2) first pc where the two instruction traces diverge (index, previous pc = the branch that read the fill-dependent value);
3) registers at the stop (STOP1) that differ between fills; 4) stack words below/above sp that equal the fill word at the stop (never-written slots)."""
import sys,re
d,case=sys.argv[1:3]
F=['00000000','5a5a5a5a']
def tr(f):
    return [l.split()[1:3] for l in open('%s/%s_%s.p2.out'%(d,case,f),errors='replace') if l.startswith('T ')]
a,b=tr(F[0]),tr(F[1]); print('trace lengths',len(a),len(b))
for i,(x,y) in enumerate(zip(a,b)):
    if x[0]!=y[0]:
        print('first divergence at step',i,'prev pc',a[i-1][0] if i else None,'fill0 pc',x[0],'fill5a pc',y[0]); break
else: print('no pc divergence in the common prefix (data-only divergence: use the registers below)')
def regs(f,mark='==STOP1=='):
    t=open('%s/%s_%s.p1.out'%(d,case,f),errors='replace').read(); t=t[t.index(mark):]
    r={}
    for m in re.finditer(r'^(r\d+|pc|lr|ctr|cr|xer)\s+(0x[0-9a-f]+)',t,re.M): r[m.group(1)]=m.group(2)
    return r,t
r0,t0=regs(F[0]); r1,t1=regs(F[1])
print('STOP1 pc fill0',r0.get('pc'),'fill5a',r1.get('pc'))
for k in sorted(set(r0)|set(r1),key=lambda s:(len(s),s)):
    if r0.get(k)!=r1.get(k): print('  reg',k,r0.get(k),r1.get(k))
w=[]
for m in re.finditer(r'^(0x[0-9a-f]+)[^:]*:\s+((?:0x[0-9a-f]{8}\s*)+)',t1,re.M):
    base=int(m.group(1),16)
    for i,x in enumerate(m.group(2).split()):
        if int(x,16)==0x5a5a5a5a: w.append(base+4*i)
print('fill word still present at',len(w),'stack/arena addresses in the STOP1 dump; first',[hex(x) for x in w[:12]])
