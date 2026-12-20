#!/usr/bin/env python3
"""emu_cov.py (fork F, Dec 19): emulator coverage of a GLEngine function under a graph-spec template, one run per value tuple.
usage: emu_cov.py SPECTEMPLATE ENTRY_HEX LO_HEX HI_HEX VARNAME=v1,v2,... [VAR2=...]   ({VAR} placeholders in the template; cross product)
prints for each tuple the executed addresses inside [LO,HI) as a leader-hit count and the union."""
import os,re,sys,io,contextlib,itertools
sys.path.insert(0,os.path.expanduser('~/wt_perf_p2/Tools/userspace/emu')); sys.path.insert(0,os.path.expanduser('~/wt_perf_p2/Tools/userspace'))
import selfcheck_specs as sc, solve_reach as sr
os.environ['SC_COVER']='1'
img=sr.Image(os.path.expanduser('~/g5logs/proof_ledger/ca/img/stock_libGLProgrammability.dylib'))
def run(spec_text,entry,tag='x',cmd=None,data=None):
    p='/tmp/claude-1000/-var-home-sam/825cd26b-b335-442f-b091-5a5b21db0d9c/scratchpad/emu_%s.spec'%tag; open(p,'w').write(spec_text)
    e=io.StringIO()
    with contextlib.redirect_stderr(e): r=sc.run(p,cmd or os.environ.get('EMU_CMD','solver_run_x.sh x ctx'),img,entry,0x4,data)
    t=e.getvalue(); m=re.search(r'COVER \S+ returned=(\w+) why=(\S+) (.*)',t)
    cov=set(int(x,16) for x in m.group(3).split() if re.fullmatch(r'[0-9a-f]+',x)) if m else set()
    return r,(m.group(1),m.group(2)) if m else None,cov
if __name__=='__main__':
    tpl=open(sys.argv[1]).read(); entry=int(sys.argv[2],16); lo=int(sys.argv[3],16); hi=int(sys.argv[4],16)
    vs=[a.split('=',1) for a in sys.argv[5:]]; names=[v[0] for v in vs]; vals=[v[1].split(',') for v in vs]
    allc=set()
    for tup in itertools.product(*vals):
        t=tpl
        for n,v in zip(names,tup): t=t.replace('{%s}'%n,v)
        r,ret,cov=run(t,entry); c=set(a for a in cov if lo<=a<hi); allc|=c
        print(dict(zip(names,tup)),r[:40],ret,len(c))
    print('union',len(allc))
