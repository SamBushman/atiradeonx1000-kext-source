#!/usr/bin/env python3
# gle_eval.py RUNDIR LEDGER BLK_TRUE [MINT] -> per-row table of gates (fork H Dec 20): trials, realDT, stock0, sameDT, rotDT, rotboth, blocks hit/total (per-trial own-call credit)
import sys,re,collections
d,led,bl=sys.argv[1:4]; MINT=int(sys.argv[4]) if len(sys.argv)>4 else 50
rows=[];ID={}
for l in open(led):
    q=l.rstrip('\n').split('\t')
    if l.startswith('#') or len(q)<2: continue
    rows.append(q[1]); ID[q[1]]=q[0]
B={}
for l in open(bl):
    p=l.split()
    if len(p)>=2: B[p[0]]=set(p[1].split(','))
pat=re.compile(r'(AT|DT) (\S+)\s+trial (\d+).*?stock st=(\d+) r3=(\S+) dg=(\S+) \| rebuilt st=(\d+) r3=(\S+) dg=(\S+)')
def scan(f):
    S=collections.defaultdict(list)
    for l in open(f,errors='replace'):
        m=pat.match(l)
        if m: S[m.group(2)].append((m.group(1),int(m.group(4)),int(m.group(7)),m.group(6)==m.group(9),m.group(5)!=m.group(8)))
    return S
H=scan(d+'/head.out'); Sm=scan(d+'/same.out'); R=scan(d+'/rot.out')
G=collections.defaultdict(list); cur={}
for x in open(d+'/covout.txt'):
    q=x.split()
    if len(q)<4: continue
    i=q[0]
    if cur.get(i)!=q[1]: cur[i]=q[1]; G[i].append([])
    G[i][-1].append(q[-1])
print('#name\ttrials\trealDT\tr3onlyDT\tstock0\tsameDT\trotDT\trotboth\tblocks\tuncov\tverdict')
for n in rows:
    h=H.get(n,[]); t_=len(h)
    real=sum(1 for k,s,r,dg,r3 in h if k=='DT' and (s!=r or not dg)); r3o=sum(1 for k,s,r,dg,r3 in h if k=='DT' and s==r and dg and r3)
    s0=sum(1 for k,s,r,dg,r3 in h if s==0)
    sdt=len(Sm.get(n,[])); rr=R.get(n,[]); rdtr=len(rr); rb=sum(1 for k,s,r,dg,r3 in rr if s==0 and r==0)
    gr=G.get(ID[n],[]); hit=set()
    for i,(k,s,r,dg,r3) in enumerate(h):
        if i>=len(gr): break
        hit.update(gr[i] if s==0 else gr[i][:-1])
    tot=B.get(ID[n],set()); un=sorted(tot-hit)
    ok = t_>=MINT and real==0 and r3o>0 and sdt==0 and s0>=20 and rdtr>=20 and rb>=20 and tot and not un
    print('\t'.join(map(str,[n,t_,real,r3o,s0,sdt,rdtr,rb,'%d/%d'%(len(hit&tot),len(tot)),','.join(un[:6]) or '-','D38-OK' if ok else 'fail'])))
