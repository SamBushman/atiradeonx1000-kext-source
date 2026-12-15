import re,sys,collections
pat = re.compile(r'^(?:AT|DT) (\S+)\s+trial (\d+) mode (\d+)\S*: stock st=(\d+) r3=([0-9a-f]+) dg=([0-9a-f]+)')
def load(fn):
    d={}
    for l in open(fn,errors='replace'):
        m=pat.match(l)
        if m: d[(m.group(1),int(m.group(2)),int(m.group(3)))]=(m.group(4),m.group(5),m.group(6))
    return d
out=[]
for st,led in (("rzp","gldptr_rz_h_plain"),("rzn","gldptr_rz_h_nan"),("ctxp","gldptr_ctx_h_plain")):
    void=set(); order=[]
    for ln in open(st+".led"):
        f=ln.rstrip("\n").split("\t")
        if not ln.startswith("#") and len(f)>=7:
            order.append(f[1]); 
            if f[6].strip()[:1]=="v": void.add(f[1])
    S=load(st+"_Sstok.at"); R=load(st+"_Rreal.at"); C=load(st+"_Rcopy.at"); M=load(st+"_Rrot_.at")
    def cnt(X,fn):
        n=t=0
        for k in S:
            if k[0]!=fn or k not in X: continue
            t+=1; a=S[k]; b=X[k]
            if fn in void: a=(a[0],a[2]); b=(b[0],b[2])
            if a!=b: n+=1
        return n,t
    for fn in order:
        c,t=cnt(C,fn); r,_=cnt(R,fn); m,_=cnt(M,fn)
        out.append((st,fn,t,c,m,r,"COVERED" if c==0 and m>0 else ("UNCOVERED(control differs)" if c>0 else "control-clean, mismatch 0 (uninformative)")))
print("stage\tfunction\ttrials\tstock_vs_copy_differ\tmismatch_differ\tstock_vs_rebuilt_differ\tstate")
for o in out: print("\t".join(map(str,o)))
