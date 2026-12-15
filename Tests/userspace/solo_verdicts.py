#!/usr/bin/env python3
"""solo_verdicts.py LEDGER OUTDIR > verdicts.tsv
OUTDIR holds Sstok/Rreal/Rcopy/Rrot_ .out (AT/DT lines, FNFUZZ_LISTDIFFS=2).
Per row: control = Sstok vs Rcopy (must be 0), mismatch = Sstok vs Rrot_ (must be >0), real = Sstok vs Rreal.
Verdict: AGREE | DIFF | UNCOVERED-control-differs | UNCOVERED-mismatch-no-effect | UNCOVERED-status14 | UNCOVERED-no-trials
r3 is ignored for void ('v') rows. A trial where any compared side has st=14 is not a result (counted in n14) and is excluded."""
import re,sys,os
pat=re.compile(r'^(?:AT|DT) (\S+)\s+trial (\d+) mode (\d+)\S*: stock st=(\d+) r3=([0-9a-f]+) dg=([0-9a-f]+)')
def load(fn):
    d={}
    for l in open(fn,errors='replace'):
        m=pat.match(l)
        if m: d[(m.group(1),int(m.group(2)),int(m.group(3)))]=(int(m.group(4)),m.group(5),m.group(6))
    return d
led,od=sys.argv[1],sys.argv[2]
rows=[]
for ln in open(led):
    f=ln.rstrip("\n").split("\t")
    if ln.startswith("#") or len(f)<7: continue
    rows.append((f[0],f[1],f[6].strip()[:1]=="v"))
S,R,C,M=[load(os.path.join(od,n+".out")) for n in ("Sstok","Rreal","Rcopy","Rrot_")]
idx={}
for k in S: idx.setdefault(k[0],[]).append(k)
print("id\tname\tverdict\ttrials\tn14_excluded\tcontrol_differ\tmismatch_differ\treal_differ")
cnt={}
for rid,fn,void in rows:
    n=n14=cd=md=rd=0
    for k in idx.get(fn,[]):
        a=S[k]; b=R.get(k); c=C.get(k); m=M.get(k)
        if b is None or c is None or m is None: continue
        if 14 in (a[0],b[0],c[0],m[0]): n14+=1; continue
        n+=1
        def key(x): return (x[0],x[2]) if void else x
        if key(a)!=key(c): cd+=1
        if key(a)!=key(m): md+=1
        if key(a)!=key(b): rd+=1
    if n==0: v="UNCOVERED-status14" if n14 else "UNCOVERED-no-trials"
    elif cd>0: v="UNCOVERED-control-differs"
    elif md==0: v="UNCOVERED-mismatch-no-effect"
    elif rd==0: v="AGREE"
    else: v="DIFF"
    cnt[v]=cnt.get(v,0)+1
    print("\t".join(map(str,(rid,fn,v,n,n14,cd,md,rd))))
sys.stderr.write("total %d rows: %s\n"%(len(rows),", ".join("%s %d"%kv for kv in sorted(cnt.items()))))
