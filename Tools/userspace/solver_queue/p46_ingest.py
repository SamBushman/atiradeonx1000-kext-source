import collections,glob,os,re,sys
D='pass46/d_solver/'
blk={}
for t in('rz','ctx','imp'):
    for l in open(f'cov3/blocks_{t}.tsv'):
        i,b=l.rstrip('\n').split('\t'); blk[(t,i)]=set(b.split(','))
import re as _re
def kclass(k):
    # watchdog kill attribution by the root pid of my chain: chain27 (15907) = out_pc; chain24/26 (27548, 11008) = rotated-control reruns (partial rot files are rejected by the >=100-trial rule); everything else = the main sweeps
    m=_re.search(r'roots \[(\d+)', k); r=int(m.group(1)) if m else 0
    return 'pc' if r==15907 else 'rotfix' if r in (27548,11008) else 'main'
def cnt(path):
    if not os.path.exists(path): return None
    t=open(path,errors='replace').read().splitlines()
    return sum(1 for l in t if l.startswith('DT')),sum(1 for l in t if l.startswith(('AT','DT')))
ALIAS={}
if os.path.exists('wt/Userspace/proof_inputs/long_name_alias.map'):
    for l in open('wt/Userspace/proof_inputs/long_name_alias.map'):
        q=l.rstrip('\n').split('\t')
        if len(q)==2: ALIAS[q[1]]=q[0]   # LNnnn alias -> real (>=96 chars) function name (harness cannot take long names)
fn=collections.defaultdict(lambda:{'hit':set(),'ids':None,'typ':None,'ev':[],'rows':set(),'hit_ns':set(),'stub':set()})
qual=0
nofault=[]
rowok={}
nonormal=[]
def typ_of(idf):
    return open(idf).read().splitlines()[2].split('ip_glprogd230_')[1].split('/')[0]
for sub in ('out4','out6','out7','out8','out13','out_pc','out_pc2','out_thr','out_nc'):
    cv=sub.replace('out','cov')
    for idf in sorted(glob.glob(f'{D}{sub}/*.id')):
        base=os.path.basename(idf)[:-3]; row,addr=base.rsplit('.',1); a=addr.rstrip('s'); row=ALIAS.get(row,row)
        P=f'{D}{sub}/{base}'
        real=cnt(P+'.real.out'); sc=cnt(P+'.sc.out'); rot=cnt(P+'.rot.out')
        if real is None or real[1]<100 or sc is None or rot is None: continue
        if sc[1]<100 or (rot[1]<100 and not glob.glob(P+'.rot[0-9]*.out') and not glob.glob(P+'.rotP.out')): continue
        if os.path.exists(D+'killed.log') and any((row in k and kclass(k)==('pc' if sub=='out_pc' else 'main')) for k in open(D+'killed.log')): continue
        sc2=cnt(P+'.sc2.out')
        if sc2 is not None and sc2[1]>=100 and sc[0]>0: sc=sc2
        rotx=None
        if rot[0]==0:
            for K in (3,7,13):
                r=cnt(P+f'.rot{K}.out')
                if r and r[1]>=100 and r[0]>0: rotx=(K,r); break
            if not rotx:
                r=cnt(P+'.rotP.out')   # strengthened partner rule (chain26): partner with differing stores/branches via ROTNAME
                if r and r[1]>=100 and r[0]>0: rotx=('P',r)
        cf=f'{D}{cv}/{base}.confirm.covout'
        if not os.path.exists(cf): continue
        hits=set(); ids=set()
        # BLOCK-CREDIT RULE (coordinator Dec 18; applied to every row): covout is per trial (ID seed mode addr, in execution order; one seed group per trial, in trial order).
        # A block counts as covered if some trial ENTERED it and did not FAULT IN IT: a faulting trial (stock st!=0) credits every block it entered before its last block; its last-entered block is the fault block and is not credited by that trial.
        # A function additionally needs >=1 stock normal-completion trial (st=0) in its qualifying rows (fault-vs-fault identical is not a close).
        st=[re.search(r'stock st=(\d+)',l) for l in open(P+'.real.out',errors='replace') if l.startswith(('AT','DT'))]
        st=[int(m.group(1)) if m else -1 for m in st]
        groups=[]; cur=None
        for x in open(cf):
            p=x.split()
            if len(p)<4: continue
            ids.add(p[0])
            if cur is None or p[1]!=cur[0]: cur=(p[1],[]); groups.append(cur)
            cur[1].append(p[-1])
        if len(groups)!=len(st): nofault.append((sub,base,'trial/seed mismatch %d/%d'%(len(groups),len(st)))); continue
        okn=0
        for (sd,bl),sv in zip(groups,st):
            if sv==0: hits.update(bl); okn+=1
            else: hits.update(bl[:-1])
        rowok[(row,typ_of(idf))]=rowok.get((row,typ_of(idf)),0)+okn
        if a not in hits or real[0]>0 or sc[0]>0 or (rot[0]==0 and not rotx): continue
        idl=open(idf).read().splitlines(); typ=idl[2].split('ip_glprogd230_')[1].split('/')[0]
        i=list(ids)[0]; f=fn[(row,typ)]
        f['hit']|=hits; f['ids']=i; f['typ']=typ; f['rows'].add(addr)
        _cm=[l for l in idl if l.startswith('cmd ')]; _m=re.search(r'FNFUZZ_STUBFN=(\S+)',_cm[0]) if _cm else None
        if _m: f['stub'].add(_m.group(1))
        else: f['hit_ns']|=hits
        f['ev'].append(f'{sub}/{addr}[{idl[0].split()[3][:8]}; sc {sc[0]}/{sc[1]}, rot {(rot[0] if not rotx else str(rotx[1][0])+" (partner +"+str(rotx[0])+")")}/{rot[1]}, real {real[0]}/{real[1]}]')
        qual+=1
# functions with a CREDITED DEVIATION (rebuilt deliberately differs from stock on some input) are not closed by a differential whose inputs may not trigger it: they stay DEVIATION-TESTED until the coordinator rules (Dec 18, H)
CRED={l.split('\t')[0] for l in open('wt/Userspace/proof_inputs/deviations_credited.tsv') if l.strip() and not l.startswith('#') and len(l.split('\t'))>1 and l.split('\t')[1]=='libGLProgrammability'}
held_dev=[]
HOLD_STUB=set()
full=[]
# STUBBED-CALLEE RULE (coordinator, Dec 18, ruling a): a function whose coverage needs rows with a stubbed callee closes only if every stubbed callee is closed. Computed here, no manual step:
# base-closed = functions closed in the previous PROOF_LEDGER.tsv that are NOT in the previous p46 ingest (those depend on this ingest); then fixpoint over the p46 candidates (a candidate is accepted once all its stubbed callees are in base-closed or already accepted).
import csv as _csv
_CL={'PROVEN-STATIC','PROVEN-SEMANTIC','VERIFIED-DIFFERENTIAL','DOCUMENTED-DEVIATION','INTEGRATION-COVERED'}
_prev=set()
_pf='wt/Userspace/proof_inputs/runs/solver_p46/glprog_solver_p46_ledger.tsv'
_ADDR={}; _BASE=set()
for _r in list(_csv.reader(open('wt/Userspace/PROOF_LEDGER.tsv'),delimiter='\t'))[1:]:
    if _r[0]!='libGLProgrammability': continue
    _a=_r[2].lower().replace('0x',''); _ADDR.setdefault(_a,[]).append(_r[1])
    if _r[5] in _CL: _BASE.add(_r[1])
DOCT={l.split('\t')[1] for l in open('wt/Userspace/proof_inputs/documented_behaviour_tested.tsv') if not l.startswith('#') and '\t' in l}   # callee closed = documented-behaviour-tested (coordinator Dec 18)
_BASE|=DOCT
if os.path.exists('before_p46_ledger.tsv'):
    pass
_P46PREV={l.split('\t')[1] for l in open('p46_prev_names.tsv')} if os.path.exists('p46_prev_names.tsv') else set()
def _callees(f):
    out=set()
    for st in f['stub']:
        for part in st.split(','):
            out.add(part.split('=')[0].lower())
    return out
def _cname(a):
    n=_ADDR.get(a); return n[0] if n else 'UNRESOLVED@'+a
_cand={ (r,t):f for (r,t),f in fn.items() if f['stub'] and (blk[(t,f['ids'])]-f['hit_ns']) and not (blk[(t,f['ids'])]-f['hit']) }
_BASE-={r for (r,t) in _cand}   # only the stub-dependent candidates are recomputed; other p46 closes keep their previous-ledger state
_acc=set(); _chg=True
while _chg:
    _chg=False
    for (r,t),f in _cand.items():
        if r in _acc: continue
        if all(_cname(a) in _BASE or _cname(a) in _acc for a in _callees(f)): _acc.add(r); _chg=True
STUBHELD={}
for (r,t),f in _cand.items():
    if r not in _acc: STUBHELD[r]=sorted(_cname(a) for a in _callees(f) if not (_cname(a) in _BASE or _cname(a) in _acc))
HOLD_STUB=set(STUBHELD)
for r,cs in sorted(STUBHELD.items()): print('STUBHELD',r,'callee(s) not closed:',cs)
for (row,typ),f in sorted(fn.items()):
    b=blk[(typ,f['ids'])]
    miss=sorted(b-f['hit'])
    if rowok.get((row,typ),0)==0: miss=miss+['NO-NORMAL-TRIAL']; nonormal.append(row)
    print(row,typ,len(f['hit']&b),'/',len(b),'missing',miss[:4],'rows',len(f['rows']))
    if not miss and row in HOLD_STUB: print('HELD-STUBBED-CALLEE',row)   # Dec 18: re-closes (normal-completion rows) whose coverage needs rows with a stubbed callee that is not itself closed: held pending coordinator ruling on the stubbed-callee rule for glprog solver rows
    elif not miss and row in CRED: held_dev.append(row)
    elif not miss:
        full.append((row,typ,f))
        if b-f['hit_ns']: print('STUBDEP',row,'blocks only covered by stubbed-callee rows:',sorted(b-f['hit_ns']),'stubs',sorted(f['stub']))
print('rows skipped (mismatch)',len(nofault),'functions without any normal trial',sorted(set(nonormal)),'qualified rows',qual,'functions full',len(full),'held for credited deviation',held_dev)
R='glprog_solver_p46'
base='wt/Userspace/proof_inputs/runs/solver_p46/'
os.makedirs(base,exist_ok=True)
open(base+R+'_ledger.tsv','w').write(''.join(f"{f['ids']}\t{r}\t-\t-\t-\t-\t-\n" for r,t,f in full))
open(base+R+'_coverage.tsv','w').write('#id\tname\tblocks_total\tblocks_hit\tuncovered\tflags\n'+''.join(f"{f['ids']}\t{r}\t{len(blk[(t,f['ids'])])}\t{len(blk[(t,f['ids'])])}\t-\t-\n" for r,t,f in full))
open(base+R+'_diffs.tsv','w').write(''.join(f'ROTDIFF\t{R}\t{r}\n' for r,t,f in full))
ev='; '.join(f"{r}: "+', '.join(f['ev']) for r,t,f in full)
line='\t'.join([R,'libGLProgrammability','solver_p46/'+R+'_ledger.tsv','0','0','solo',str(len(full)),'0',R,'solver_p46/'+R+'_diffs.tsv','yes',f'0:{len(full)}','solver_p46/'+R+'_coverage.tsv','fork H, Dec 18; image us_d230ada0/sbs fbb8ab13... (build of d230ada0, glprog md5 d485e1f5); binaries fnfuzz_stubfn_cov 5c8ee2f3 / cov3 f90e4416 / cov4 d7aefd8b (prefix per row); evidence rows: '+ev,'solver-forced graph specs; stock-side block coverage; per function: UNION of the 100-trial confirm covouts of its qualifying target rows (5-trial screen, then 100 trials: stock-copy 0 differ, rotated control differs, real 0 DT, target block hit); every true-extent block hit','solver_p46/'+R+'_diffs.tsv',R,'100'])
rt='wt/Userspace/proof_inputs/runs.tsv'
L=[l for l in open(rt) if not l.startswith(R+'\t')]+[line+'\n']
open(rt,'w').writelines(L)
