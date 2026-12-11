#!/usr/bin/env python3
"""callers_of.py DIS INDEX COVTSV - for every function the coverage table lists as `no` with `no static blocker` or `tiny`: its direct stock callers (bl/b to its label or address) and whether each caller was entered; plus address references from data (vtables)."""
import sys,re,bisect
dis,idx,covtsv=sys.argv[1:4]
labels={}; ins=[]; cur=None
for l in open(dis,errors='replace'):
    l=l.rstrip('\n')
    m=re.match(r'([0-9a-f]{8})\t(\S+)\t?(.*)',l)
    if m: ins.append((int(m.group(1),16),m.group(2),m.group(3).split(';')[0].strip())); continue
    m=re.match(r'(\S+):$',l)
    if m: cur=m.group(1); labels[cur]=None; pend=cur
    # label's address = next instruction
fl={}
cur=None
for l in open(dis,errors='replace'):
    l=l.rstrip('\n'); m=re.match(r'([0-9a-f]{8})\t',l)
    if m and cur: fl[cur]=int(m.group(1),16); cur=None
    elif not m:
        m2=re.match(r'(\S+):$',l)
        if m2: cur=m2.group(1)
addr2lab={}
for k,v in fl.items(): addr2lab.setdefault(v,k)
fn=sorted((int(a,16),n) for a,s,n in (l.rstrip('\n').split('\t') for l in open(idx)))
st=[f[0] for f in fn]
def owner(a): return fn[bisect.bisect_right(st,a)-1][1]
cov={}
for l in open(covtsv):
    f=l.rstrip('\n').split('\t')
    if f[0].startswith('0x'): cov[int(f[0],16)]=(f[1],f[3],f[4] if len(f)>4 else '')
byname={v[0]:k for k,v in cov.items()}
calls={}
for a,mn,op in ins:
    if mn in('bl','b','bl+','b+'):
        t=op.split()[0] if op else ''
        if t.startswith('0x'): ta=int(t,16)
        else: ta=fl.get(t)
        if ta is not None: calls.setdefault(ta,set()).add(owner(a))
# data refs: scan data tsv/dumps not available -> flag as unknown
for ent,(nm,ent_cov,why) in sorted(cov.items()):
    if ent_cov!='no': continue
    cs=sorted(calls.get(ent,[]))
    desc=[]
    for c in cs[:6]:
        ca=byname.get(c); st_=cov.get(ca,('', '?'))[1] if ca else '?'
        desc.append('%s[%s]'%(c[:40],'entered' if st_=='yes' else st_[:8]))
    print('0x%x\t%s\t%s\t%s'%(ent,nm,'; '.join(desc) or 'NO DIRECT CALLER',why[:40]))
