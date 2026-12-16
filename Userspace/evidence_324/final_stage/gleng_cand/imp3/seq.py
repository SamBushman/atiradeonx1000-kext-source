import re,sys
def blocks(path):
    L=open(path,errors="replace").read().split("\n")
    B=[];cur=None
    i=0
    while i<len(L):
        m=re.match(r"\s*\[(stock|rebuilt) call (\d+)\] (.*)",L[i])
        if m:
            side,n,rest=m.group(1),int(m.group(2)),m.group(3)
            ret=None
            if i+1<len(L) and "->" in L[i+1]: ret=L[i+1].split("->")[1].strip(); i+=1
            if n==1 or cur is None or cur[0]!=side:
                cur=[side,[]]; B.append(cur)
            cur[1].append((n,rest,ret))
        i+=1
    return B
B=blocks(sys.argv[1])
print(len(B),"blocks",[ (b[0],len(b[1])) for b in B[-6:]])
S=[b for b in B if b[0]=="stock"][-1][1]; R=[b for b in B if b[0]=="rebuilt"][-1][1]
print("last stock calls",len(S),"rebuilt",len(R))
for k in range(max(len(S),len(R))):
    s=S[k] if k<len(S) else None; r=R[k] if k<len(R) else None
    if s is None or r is None or s[1]!=r[1] or s[2]!=r[2]:
        print("first differing call index",k+1); 
        for j in range(max(0,k-2),min(max(len(S),len(R)),k+4)):
            print("  S",S[j] if j<len(S) else None); print("  R",R[j] if j<len(R) else None)
        break
else: print("call sequences and returns identical")
print("---- name+return+first-3-args comparison")
for k in range(max(len(S),len(R))):
    s=S[k] if k<len(S) else None; r=R[k] if k<len(R) else None
    f=lambda x: None if x is None else (x[1].split("(")[0], x[2], tuple(x[1].split("(")[1].rstrip(")").split()[:2]))
    if f(s)!=f(r):
        print("first differing at",k+1)
        for j in range(max(0,k-3),min(max(len(S),len(R)),k+5)):
            print("  S",S[j] if j<len(S) else None); print("  R",R[j] if j<len(R) else None)
        break
else: print("identical by name, return and first two args")
