import sys,re,random
sys.path.insert(0,'.')
import classify_ret as C, retdef as R
cp={}
def show(c,n,cls,ev):
    if c not in cp: cp[c]=C.Corpus(c)
    X=cp[c]; F=[a for a,(nm,s) in X.fns.items() if nm==n][0]
    ins,end=X.ins[F]; pcs=sorted(p for p,i in ins.items() if i)
    print('====',c,n,hex(F),'size',len(pcs)*4,'->',cls); print('   ',ev[:230])
    ex=[p for p in pcs if R.is_ret(ins[p]) or (ins[p].mnemonic in('b','ba') and R.target(ins[p]) is not None and not(F<=R.target(ins[p])<end))]
    for p in ex[:2]:
        k=pcs.index(p); 
        for q in pcs[max(0,k-6):k+1]: print('     %x %s %s'%(q,ins[q].mnemonic,ins[q].op_str))
        print('     --')
    cs=X.callers.get(F,[])[:1]
    for (a,pc,kind) in cs:
        i2,e2=X.ins[a]; p2=sorted(x for x in i2 if i2[x])
        print('   caller',X.fns[a][0],kind,hex(pc))
        k=p2.index(pc)
        for q in p2[max(0,k-1):k+5]: print('       %x %s %s'%(q,i2[q].mnemonic,i2[q].op_str))
if __name__=='__main__':
    corp=sys.argv[1]; cls=sys.argv[2]; k=int(sys.argv[3]); seed=int(sys.argv[4])
    rows=[(lambda q:[q[1],q[0],q[2],q[3]])(l.rstrip('\n').split('\t')) for l in open('class725.tsv') if not l.startswith('#')]
    sel=[r for r in rows if r[1]==corp and r[2]==cls]
    random.seed(seed); random.shuffle(sel)
    for r in sel[:k]: show(r[1],r[0],r[2],r[3])
