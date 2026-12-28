#!/usr/local/bin/python3
# covaudit.py DIR... : COVBLOCKS first-image artefact audit (fork H, coordinator Dec 28 ruling).
# Per row: trials where the stock (first image) status/r3 under the COVBLOCKS head leg (head.out, LISTDIFFS=2, all trials)
# differs from the stock status/r3 of the SAME trial in the plain rot leg (rot.out, no COVBLOCKS, DT lines only) -> 'vs_plain';
# plus the number of same-copy DT lines (plain stock-vs-stockcopy) -> 'same_dt'.
import re,sys,os,collections
R=re.compile(r'^(AT|DT) (\S+)\s+trial (\d+) mode (\d+): stock st=(\d+) r3=([0-9a-f]+)(?: dg=\S+)? \| rebuilt st=(\d+) r3=([0-9a-f]+)')
def load(p):
    d={}
    try:
        for l in open(p,errors='replace'):
            m=R.match(l)
            if m: d[(m.group(2),int(m.group(3)))]=(int(m.group(5)),m.group(6))
    except IOError: pass
    return d
print('#dir\trow\ttrials_cov\tcompared\tmismatch_vs_plain\tstockst_mismatch\tsame_dt')
for D in sys.argv[1:]:
    h=load(D+'/head.out'); r=load(D+'/rot.out'); s=load(D+'/same.out')
    if not h or not os.path.exists(D+'/covout.txt'): continue
    cnt=collections.defaultdict(lambda:[0,0,0,0,0])
    for (n,t),v in h.items():
        c=cnt[n]; c[0]+=1
        if (n,t) in r:
            c[1]+=1
            if r[(n,t)]!=v: c[2]+=1
            if r[(n,t)][0]!=v[0]: c[3]+=1
    for (n,t) in s: cnt[n][4]+=1
    for n,c in cnt.items(): print('%s\t%s\t%d\t%d\t%d\t%d\t%d'%(os.path.basename(D.rstrip("/")),n,*c))
