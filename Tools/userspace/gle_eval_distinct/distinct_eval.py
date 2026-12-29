#!/usr/bin/env python3
# distinct_eval.py HEAD.out ROT.out -> per-row lines vs DISTINCT trial counts (coordinator ruling Dec 28: gates count distinct trial ids; two modes with identical args = one trial)
# key = (trial id, args). A key is stock-normal / both-normal only if EVERY line of that key is. fork H Dec 28
import re,collections,sys
PAT=re.compile(r'^(AT|DT)\s+(\S+)\s+trial (\d+) mode (\d+): stock st=(\d+) r3=\S+ dg=\S+ \| rebuilt st=(\d+) r3=\S+ dg=\S+ \| args (.*)$')
def scan(path):
    S=collections.defaultdict(dict)   # name -> {(trial,mode):(kind,sst,rst,args)}
    for l in open(path,errors='replace'):
        m=PAT.match(l.rstrip('\n'))
        if m:
            S[m.group(2)][(int(m.group(3)),int(m.group(4)))]=(m.group(1),int(m.group(5)),int(m.group(6)),m.group(7).strip())
    return S
def counts(rows, kind):
    # rows: {(trial,mode):(k,s,r,args)} -> lines, distinct for trials / stock0 / bothnormal
    lines=len(rows); st0l=sum(1 for v in rows.values() if v[1]==0); bnl=sum(1 for v in rows.values() if v[1]==0 and v[2]==0)
    g=collections.defaultdict(list)
    for (t,mo),v in rows.items(): g[(t,v[3])].append(v)
    td=len(g); s0d=sum(1 for vs in g.values() if all(x[1]==0 for x in vs)); bnd=sum(1 for vs in g.values() if all(x[1]==0 and x[2]==0 for x in vs))
    return lines,st0l,bnl,td,s0d,bnd
def per_row(head,rot):
    H=scan(head); R=scan(rot) if rot else {}
    out={}
    for n,rows in H.items():
        l,s0l,_,td,s0d,_=counts(rows,'h')
        rr={k:v for k,v in R.get(n,{}).items() if v[0]=='DT'}
        rl,_,bnl,rtd,_,bnd=counts(rr,'r') if rr else (0,0,0,0,0,0)
        out[n]=dict(trials_l=l,trials_d=td,stock0_l=s0l,stock0_d=s0d,rotboth_l=bnl,rotboth_d=bnd)
    return out
def selftest():
    import tempfile
    h=[];r=[]
    for t in range(30):
        for mo in (0,1):
            h.append('AT RowA trial %d mode %d: stock st=0 r3=1 dg=2 | rebuilt st=0 r3=1 dg=2 | args 5 6'%(t,mo))
            h.append('AT RowB trial %d mode %d: stock st=0 r3=1 dg=2 | rebuilt st=0 r3=1 dg=2 | args %d %d'%(t,mo,t,mo))
            r.append('DT RowA trial %d mode %d: stock st=0 r3=1 dg=2 | rebuilt st=0 r3=2 dg=2 | args 5 6'%(t,mo))
            r.append('DT RowB trial %d mode %d: stock st=0 r3=1 dg=2 | rebuilt st=0 r3=2 dg=2 | args %d %d'%(t,mo,t,mo))
    d=tempfile.mkdtemp(); open(d+'/h','w').write('\n'.join(h)+'\n'); open(d+'/r','w').write('\n'.join(r)+'\n')
    o=per_row(d+'/h',d+'/r')
    assert o['RowA']['trials_l']==60 and o['RowA']['trials_d']==30 and o['RowA']['stock0_d']==30 and o['RowA']['rotboth_l']==60 and o['RowA']['rotboth_d']==30, o
    assert o['RowB']['trials_d']==60 and o['RowB']['rotboth_d']==60, o
    print('distinct_eval selftest OK (duplicate-mode row A: 60 lines = 30 distinct; distinct-args row B: 60 = 60)')
if __name__=='__main__':
    if sys.argv[1:2]==['--selftest']: selftest(); sys.exit(0)
    o=per_row(sys.argv[1],sys.argv[2] if len(sys.argv)>2 else None)
    for n,v in o.items(): print(n,v)
