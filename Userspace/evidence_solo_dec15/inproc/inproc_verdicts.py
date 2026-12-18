#!/usr/bin/env python3
"""inproc_verdicts.py LEDGER REAL.out[,REAL2.out..] SC.out[,..] ROT.out[,..] [SKIPLIST] > verdicts.tsv
In-process two-image runs (FNFUZZ_LISTDIFFS=2: an AT line per agreeing trial, a DT line per differing trial, each with stock | rebuilt results).
REAL = stock vs head; SC = stock vs its byte copy (control, must be 0); ROT = stock vs head with rotated offsets (mismatch control, must be >0).
Per row only trials present in ALL THREE outputs are compared (trial indices/seeds are shared: seed = f(trial, row id), so a shortened row is a prefix); a trial with st 14 on either side in any of the three is excluded.
Columns: id name verdict common informative n14_excluded control_differ mismatch_differ real_differ
Verdicts (NO-ROT-CONTROL-AGREE/-DIFF: real and stock-copy control complete, rotated control not yet run: not closed): AGREE | DIFF | UNCOVERED-control-differs | UNCOVERED-mismatch-no-effect | UNCOVERED-status14 | UNCOVERED-few-informative (<50) | UNCOVERED-alarm-stub (row in SKIPLIST, never run) | UNCOVERED-no-trials. r3 ignored on void rows."""
import re,sys
pat=re.compile(r'^(?:AT|DT) (\S+)\s+trial (\d+) mode (\d+)\S*: stock st=(\d+) r3=([0-9a-f]+) dg=([0-9a-f]+) \| rebuilt st=(\d+) r3=([0-9a-f]+) dg=([0-9a-f]+)')
def load(fns):
    d={}
    for fn in fns.split(","):
        for l in open(fn,errors='replace'):
            m=pat.match(l)
            if m: d[(m.group(1),int(m.group(2)),int(m.group(3)))]=(int(m.group(4)),m.group(5),m.group(6),int(m.group(7)),m.group(8),m.group(9))
    return d
rows=[]
for ln in open(sys.argv[1]):
    f=ln.rstrip("\n").split("\t")
    if ln.startswith("#") or len(f)<7: continue
    rows.append((f[0],f[1],f[6].strip()[:1] in ("v","d")))
R,C,M=load(sys.argv[2]),load(sys.argv[3]),load(sys.argv[4])
skip=set(l.strip() for l in open(sys.argv[5])) if len(sys.argv)>5 else set()
R17=load(sys.argv[6]) if len(sys.argv)>6 else {}
idx={}
for k in R: idx.setdefault(k[0],[]).append(k)
print("id\tname\tverdict\tcommon\tinformative\tn14_excluded\tcontrol_differ\tmismatch_differ\treal_differ\trot1_differ\trot17_differ")
cnt={}
for rid,fn,void in rows:
    common=n=n14=cd=md=rd=0; nr=common2=n2=cd2=rd2=0
    for k in idx.get(fn,[]):
        a=R[k]; c=C.get(k); m=M.get(k)
        if c is None: continue
        if m is None: nr+=1
        trio=(a,c) if m is None else (a,c,m)
        if m is not None: common+=1
        else: common2+=1
        if any(x[0]==14 or x[3]==14 for x in trio): n14+=1; continue
        def df(x): return (x[0],x[2])!=(x[3],x[5]) or (not void and x[1]!=x[4])
        if m is None: n2+=1; cd2+=df(c); rd2+=df(a); continue
        n+=1; cd+=df(c); md+=df(m); rd+=df(a)
    md17=0; n17=0
    for k in idx.get(fn,[]):
        a=R[k]; c=C.get(k); m=R17.get(k)
        if c is None or m is None: continue
        if any(x[0]==14 or x[3]==14 for x in (a,c,m)): continue
        n17+=1
        x=m
        if (x[0],x[2])!=(x[3],x[5]) or (not void and x[1]!=x[4]): md17+=1
    md1=md
    if common>0 and md==0 and md17>0: md=md17
    if common==0 and n2>=50 and fn not in skip: v="UNCOVERED-control-differs" if cd2>0 else ("NO-ROT-CONTROL-AGREE" if rd2==0 else "NO-ROT-CONTROL-DIFF"); n=n2; cd=cd2; rd=rd2; md=-1
    elif common==0: v="UNCOVERED-alarm-stub" if fn in skip else "UNCOVERED-no-trials"
    elif n==0: v="UNCOVERED-status14"
    elif n<50: v="UNCOVERED-few-informative"
    elif cd>0: v="UNCOVERED-control-differs"
    elif md==0: v="UNCOVERED-mismatch-no-effect"
    elif rd==0: v="AGREE"
    else: v="DIFF"
    cnt[v]=cnt.get(v,0)+1
    print("\t".join(map(str,(rid,fn,v,common,n,n14,cd,md,rd,md1,md17))))
sys.stderr.write("total %d rows: %s\n"%(len(rows),", ".join("%s %d"%kv for kv in sorted(cnt.items()))))
