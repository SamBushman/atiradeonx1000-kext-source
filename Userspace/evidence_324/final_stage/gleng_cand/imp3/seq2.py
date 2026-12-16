import sys,re
sys.argv=[sys.argv[0],sys.argv[1]]
exec(open('/tmp/seq.py').read().split('B=blocks')[0])
B=blocks(sys.argv[1])
S=[b for b in B if b[0]=="stock"][-1][1]; R=[b for b in B if b[0]=="rebuilt"][-1][1]
def key(x): return (x[1].split("(")[0], x[2])
for k in range(max(len(S),len(R))):
    s=S[k] if k<len(S) else None; r=R[k] if k<len(R) else None
    if s is None or r is None or key(s)!=key(r):
        print("first differing by name+return at call",k+1,"of",len(S),len(R))
        for j in range(max(0,k-2),min(max(len(S),len(R)),k+3)):
            print("  S",S[j] if j<len(S) else None); print("  R",R[j] if j<len(R) else None)
        break
else: print("names and return values identical for all",len(S),"calls")
