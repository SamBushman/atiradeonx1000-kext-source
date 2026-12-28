#!/usr/bin/env python3
"""Build gleng_listexec3.spec = F277 baseline types (header up to first func) + overlay types + func blocks for CopyPixels/DrawPixels/DrawArraysOrElements ListExec (G, Dec 28). usage: gen.py OUT"""
import sys,re
B='../gleng_f277_cov_specs_dec28/baseline_famF27.spec'
src=open(B).read().split('\n')
head=[]
for l in src:
    if l.startswith('func '): break
    head.append(l)
def body(name):
    out=[];on=False
    for l in head:
        if l.startswith('type %s '%name): on=True; continue
        if on and l.startswith('type '): break
        if on: out.append(l)
    return out
BASE='R24x65_R24x64_R24x63_5e0a4ddd'
ov=open('overlay.txt').read().split('\n')
txt='\n'.join(head+ov)+'\n'
open(sys.argv[1],'w').write(txt)
