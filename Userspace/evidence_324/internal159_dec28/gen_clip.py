#!/usr/bin/env python3
"""G Dec 28: InterpolClip-only specs with signed-float vertex fields (the auto specs randfill with bound 0x40000000 = only positive floats, so the clip-compare blocks that need negative coordinates are never reached).
usage: gen_clip.py N  -> auto_cfc_0N.spec, ledger_cfc_0N.tsv (rows named _gleInterpolClip* of ledger_cf_0N.tsv)"""
import sys,re
n=sys.argv[1]
led=open('ledger_cf_%s.tsv'%n).read().split('\n')
keep=[l for l in led if l.startswith('#') or (len(l.split('\t'))>1 and l.split('\t')[1].startswith('_gleInterpolClip'))]
names={l.split('\t')[1] for l in keep if not l.startswith('#')}
open('ledger_cfc_%s.tsv'%n,'w').write('\n'.join(keep)+'\n')
F=['0','0x3f800000','0xbf800000','0x3f000000','0xbf000000','0x40000000','0xc0000000','0x40400000']
W=['0x3f800000','0x40000000','0x3f000000','0x40400000','0x3f800000','0xbf800000','0','0x3f800000']
src=open('auto_cf_%s.spec'%n).read().split('\n')
# split into blocks
blocks=[];cur=[]
for l in src:
    if (l.startswith('type ') or l.startswith('func ')) and cur: blocks.append(cur);cur=[]
    cur.append(l)
blocks.append(cur)
funcs={};types={}
for b in blocks:
    h=b[0].split()
    if h[0]=='func': funcs[h[1]]=b
    elif h[0]=='type': types[h[1]]=b
out=[];need=set()
hdr=[l for l in src[:src.index(next(x for x in src if x.startswith(('type ','func '))))]]
for nm in names:
    b=funcs.get(nm)
    if not b: print('no func',nm);continue
    for i,l in enumerate(b):
        if l.split()[:3]==['arg','4','pick']: b[i]='  arg 4 pick 1 2 4 8 0x10 0x20 0 3'
    out.append(b)
    for l in b:
        t=l.split()
        if len(t)>=4 and t[0]=='arg' and t[2]=='ptr': need.add(t[3])
    for l in b:
        t=l.split()
        if len(t)>=4 and t[0]=='arg' and t[1] in('1','2') and t[2]=='ptr':
            tb=types[t[3]]
            tb+=['  pick 0x10 '+' '.join(F),'  pick 0x14 '+' '.join(F),'  pick 0x18 '+' '.join(F),'  pick 0x1c '+' '.join(W)]
res=hdr[:]
for tn in sorted(need): res+=types[tn]
for b in out: res+=b
open('auto_cfc_%s.spec'%n,'w').write('\n'.join(res)+'\n')
print(n,len(names),'rows',len(need),'types')
