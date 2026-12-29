#!/usr/bin/env python3
# gle_eval.py RUNDIR LEDGER BLK_TRUE [MINT] -> per-row table of gates (fork H Dec 20): trials, realDT, stock0, sameDT, rotDT, rotboth, blocks hit/total (per-trial own-call credit)
import sys,re,collections,os
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import distinct_eval as DE   # coordinator ruling Dec 28: gates count DISTINCT trial ids (two modes with identical args = one trial)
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
pat=re.compile(r'(AT|DT) (\S+)\s+trial (\d+).*?stock st=(\d+).*?rebuilt st=(\d+)')
def scan(f):
    S=collections.defaultdict(list)
    for l in open(f,errors='replace'):
        m=pat.match(l)
        if m: S[m.group(2)].append((m.group(1),int(m.group(4)),int(m.group(5))))
    return S
H=scan(d+'/head.out'); Sm=scan(d+'/same.out'); R=scan(d+'/rot.out')
DH=DE.scan(d+'/head.out'); DR=DE.scan(d+'/rot.out')
G=collections.defaultdict(list); cur={}
for x in open(d+'/covout.txt'):
    q=x.split()
    if len(q)<4: continue
    i=q[0]
    if cur.get(i)!=q[1]: cur[i]=q[1]; G[i].append([])
    G[i][-1].append(q[-1])
print('#name\ttrials\trealDT\tstock0\tsameDT\trotDT\trotboth\tblocks\tuncov\tverdict\tlines(trials,stock0,rotDT,rotboth)')
for n in rows:
    h=H.get(n,[]); t=len(h); rdt=sum(1 for k,s,r in h if k=='DT'); s0=sum(1 for k,s,r in h if s==0)
    sdt=sum(1 for k,s,r in Sm.get(n,[]) if k=='DT'); rr=[x for x in R.get(n,[]) if x[0]=='DT']; rdtr=len(rr); rb=sum(1 for k,s,r in rr if s==0 and r==0)
    _hl,_s0l,_,_td,_s0d,_=DE.counts(DH.get(n,{}),'h'); _rr={k:v for k,v in DR.get(n,{}).items() if v[0]=='DT'}
    _rl,_,_rbl,_rtd,_,_rbd=DE.counts(_rr,'r') if _rr else (0,0,0,0,0,0)
    _lines='%d,%d,%d,%d'%(t,s0,rdtr,rb)
    t,s0,rdtr,rb=_td,_s0d,_rtd,_rbd   # distinct-trial counts drive every gate
    gr=G.get(ID[n],[]); hit=set()
    for i,(k,s,r) in enumerate(h):
        if i>=len(gr): break
        hit.update(gr[i] if s==0 else gr[i][:-1])
    tot=B.get(ID[n],set()); un=sorted(tot-hit)
    ok = t>=MINT and rdt==0 and sdt==0 and s0>=20 and rdtr>=20 and rb>=20 and tot and not un
    print('\t'.join(map(str,[n,t,rdt,s0,sdt,rdtr,rb,'%d/%d'%(len(hit&tot),len(tot)),','.join(un[:6]) or '-','PASS' if ok else 'fail',_lines])))
