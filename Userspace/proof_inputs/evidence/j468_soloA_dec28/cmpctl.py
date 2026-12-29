import sys,re,os
D=sys.argv[1]
exec(open('g460/solo_norm_cmp.py').read().split("def load")[0].split('D=sys.argv[1]')[1])
def load(f): return [N(l) for l in open(os.path.join(D,f),errors='replace')]
def raw(f): return open(os.path.join(D,f),errors='replace').read().split('\n')
def fl(f): return sum(1 for l in raw(f+'.out') if 'RUNINIT' in l or l.startswith('ND '))
def cmp(a,b,name):
    A,B=load(a+'.out'),load(b+'.out'); R=sum(1 for x,y in zip(raw(a+'.out'),raw(b+'.out')) if x!=y)
    d=[(i,x,y) for i,(x,y) in enumerate(zip(A,B)) if x!=y]
    rc=lambda f: open(os.path.join(D,f+'.rc')).read().strip()
    ok=len(A)==len(B) and not d and rc(a)==rc(b)
    print('%s: %s vs %s lines %d/%d raw-diff %d norm-diff %d rc %s/%s flags %d/%d -> %s'%(name,a,b,len(A),len(B),R,len(d),rc(a),rc(b),fl(a),fl(b),'PASS' if ok else 'FAIL'))
    for i,x,y in d[:4]: print('  <',x[:190]); print('  >',y[:190])
    return ok
r=[cmp('c2r_17','c2r_17b','NOISE cov17 repeat'),cmp('c2_18','c2_18b','NOISE cov18 repeat'),cmp('c2r_17','c2_18','C2prime'),cmp('c3r_17','c3_18','C3prime'),cmp('c4_17','c4_18','C4prime')]
print('flag lines c2r_17 %d c2_18 %d c3_18 %d c4_17 %d c4_18 %d'%(fl('c2r_17'),fl('c2_18'),fl('c3_18'),fl('c4_17'),fl('c4_18')))
print('C3 flags must be 0:',fl('c3_18')==0); print('OVERALL',all(r) and fl('c3_18')==0)
