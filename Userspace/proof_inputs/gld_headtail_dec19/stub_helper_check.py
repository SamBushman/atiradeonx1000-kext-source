#!/usr/bin/env python3
"""stub_helper_check.py STOCK_IMG STOCK_ADDR HEAD_IMG HEAD_ADDR (fork F, Dec 19): section-relative comparison of dyld_stub_binding_helper (48 bytes, 12 instructions).
Every instruction pair `addis rX,rY,hi` + `lwz rX,lo(rX)` is resolved to its absolute data address using the pc of the `bl`-set LR (bdnzl +4 -> mflr), then reported as SECTION+offset
in each image; the helper is equal when the opcode sequence is identical and every resolved slot is the same (section name, offset-in-section) pair.  Run: python3 stub_helper_check.py <stock gld> 1740 <head gld> c80"""
import sys,os
sys.path.insert(0,os.path.expanduser('~/wt_perf_p2/Tools/userspace'))
import machoutil, callflow as C
def analyse(path,addr,stock):
    img=C.Img(path,stock); m=img.m; d=C.decode(img,addr,addr+0x30); seq=[]; res=[]; lr=None; regs={}
    for a in sorted(d):
        i=d[a]; seq.append(i.m+' '+','.join(i.ops))
    # fixed pattern: mflr r0; bdnzl .+4; mflr r12; mtlr r0; mr r0,r12; addis; lwz; mtctr; mr r12,r0; addis; lwz; bctr
    pcs=sorted(d); base=pcs[2]    # the mflr r12 after bdnzl: r12 = address of that instruction
    for k in (5,9):
        hi=int(d[pcs[k]].ops[2],0); lw=d[pcs[k+1]]; off=lw.ops[1].split('(')[0]; off=int(off,0)
        tgt=(base+(hi<<16)+off)&0xffffffff
        sec=[s for s in m.secs if s['addr']<=tgt<s['addr']+max(s['size'],1)]
        res.append((hex(tgt),sec[0]['seg']+','+sec[0]['name'] if sec else '?', tgt-(sec[0]['addr'] if sec else 0)))
    return [s.split()[0] for s in seq],res
a=analyse(sys.argv[1],int(sys.argv[2],16),True); b=analyse(sys.argv[3],int(sys.argv[4],16),False)
print('opcodes equal:',a[0]==b[0],a[0])
for n,x,y in zip(('ctr<-lazy binder slot','r12<-mach header slot'),a[1],b[1]): print(n,'| stock',x,'| head',y,'| section-relative equal:',x[1:]==y[1:])
