import sys,re,random,os
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0,'/tmp/claude-1000/-var-home-sam/825cd26b-b335-442f-b091-5a5b21db0d9c/scratchpad')
import emu_cov_glp as E, pickcov
def cov(specfile,lo,n,stubs,data,N=40,seed=1,fn=None):
    """stubs: list of (stock_addr, head_addr, [values]) -> every combination of one value per stub per run set"""
    t=open(specfile).read(); R=random.Random(seed); allc=set(); import itertools
    for vals in itertools.product(*[s[2] for s in stubs]) if stubs else [()]:
        cmd='solver_run_x.sh x imp'+(' FNFUZZ_STUBFN='+','.join('%s=%s:%s'%(s[0],s[1],v) for s,v in zip(stubs,vals)) if stubs else '')
        c_run=set()
        for i in range(N):
            r,ret,c=E.run(pickcov.samples(t,R),lo,'m',cmd,data)
            c_run|={a for a in c if lo<=a<lo+n}
        allc|=c_run; print(vals,r[:50],ret,len(c_run),len(allc),'of',n//4)
    return allc
if __name__=='__main__': pass
