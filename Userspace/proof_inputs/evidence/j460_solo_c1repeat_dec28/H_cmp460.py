import sys,re
sys.argv=['x','.']
src=open('/home/sam/g5logs/proof_ledger/h7/g460/solo_norm_cmp.py').read().split('def load')[0]
exec(src.split('D=sys.argv[1]')[0]+'D="."\n'+'def N'+src.split('def N')[1])
def L(f): return [N(l) for l in open(f+'.out',errors='replace')]
def rc(f): return open(f+'.rc').read().split()[0]
def raw(a,b): return sum(1 for x,y in zip(open(a+'.out',errors='replace'),open(b+'.out',errors='replace')) if x!=y)
def fl(f): return sum(1 for l in open(f+'.out',errors='replace') if 'RUNINIT' in l or l.startswith('ND '))
for a,b in [('x17_a','x17_b'),('x18_a','x18_b'),('s17_a','s17_b'),('s18_a','s18_b'),('x17_a','x18_a'),('x17_b','x18_b'),('s17_a','s18_a'),('s17_b','s18_b')]:
    A,B=L(a),L(b); d=[(x,y) for x,y in zip(A,B) if x!=y]
    print(a,b,'lines',len(A),len(B),'raw',raw(a,b),'norm',len(d),'rc',rc(a),rc(b),'PASS' if len(A)==len(B) and not d and rc(a)==rc(b) else 'FAIL', 'flags',fl(a),fl(b))
    for x,y in d[:3]: print('  <',x[:180]); print('  >',y[:180])
