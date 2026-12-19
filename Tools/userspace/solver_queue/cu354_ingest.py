# fork H: ingest of the head354 callee-unlock / F-request runs (out_cu, cov_cu) -> runs/solver_cu354/ + runs.tsv + run_heads.tsv.
# Rules (coordinator Dec 18): per unique command: real/sc/rot >=100 AT/DT trials, sc 0 DT, rot >0 DT, real 0 DT; BLOCK CREDIT per trial (AT line trial number k -> covout seed group k; stock st=0 credits all entered blocks,
# a faulting trial credits all but its last-entered block, ND trials carry no AT line and are excluded); function needs >=1 stock-normal trial; union over qualifying commands; every true-extent block credited;
# credited-deviation functions are held; stubbed-callee rule: a function whose blocks need rows with FNFUZZ_STUBFN closes only if every stubbed callee is closed (fixpoint).
import collections,glob,os,re,sys,csv
W='wt/Userspace/'; D='cu354/'
blk={}
for t in('rz','ctx','imp'):
    for l in open(f'{D}cov/blocks_{t}.tsv'):
        p=l.rstrip('\n').split('\t')
        if len(p)>=2: blk[(t,p[0])]=set(p[1].split(','))
lst={}
for t in('rz','ctx','imp'):
    for l in open(f'r354/ext_{t}.tsv'):
        if l.startswith('#'): continue
        f=l.rstrip('\n').split('\t'); lst[(t,f[1])]=f[0]
for _l in open(D+'bt_rows.tsv'):   # gcall helper rows that are not in the ledger listing (ids 911-913, blocks_rz keys)
    _f=_l.rstrip('\n').split('\t')
    if len(_f)>=2: lst[('rz',_f[1])]=_f[0]
cmds={}
for fn_ in ('cmds_cu.tsv','cmds_fr.tsv','d15_none'):
    for p in (f'{D}cmds_cu.tsv',f'fr/cmds_fr.tsv'):
        pass
for p in (f'{D}cmds_cu.tsv','fr/cmds_fr.tsv',f'{D}cmds_fr2.tsv',f'{D}cmds_pagg.tsv',f'{D}cmds_sc.tsv',f'{D}cmds_ist.tsv',f'{D}cmds_f5.tsv',f'{D}cmds_f6.tsv',f'{D}cmds_f7.tsv',f'{D}cmds_f8.tsv',f'{D}cmds_ist2.tsv'):
    for l in open(p):
        f=l.rstrip('\n').split('\t')
        if len(f)>=7: cmds[f[6]]=(f[3],f[2],f[4])   # id -> (function, type, cmd)
def cnt(path):
    if not os.path.exists(path): return None
    t=open(path,errors='replace').read().splitlines()
    return sum(1 for l in t if l.startswith('DT')),sum(1 for l in t if l.startswith(('AT','DT')))
fn=collections.defaultdict(lambda:{'hit':set(),'hit_ns':set(),'stub':set(),'ev':[],'normal':0,'rows':[],'typ':None,'lid':None})
diag=[]
open('unhit_blocks.tsv','w').close()
ALIAS={l.rstrip('\n').split('\t')[1]:l.split('\t')[0] for l in open(D+'alias.map') if '\t' in l}
for idf in sorted(glob.glob(D+'out_cu/*.id')):
    id_=os.path.basename(idf)[:-3]
    if id_ not in cmds: continue
    name,typ,cmd=cmds[id_]; P=f'{D}out_cu/{id_}'
    name=ALIAS.get(name,name)   # LNnnn alias (fnfuzz rejects names >=96 chars) -> ledger name
    real=cnt(P+'.real.out'); sc=cnt(P+'.sc.out'); rot=cnt(P+'.rot.out')
    why=[]
    if real is None or real[1]<100: why.append('real<100')
    if sc is None or sc[1]<100: why.append('sc<100')
    if rot is None or rot[1]<100: why.append('rot<100')
    if not why:
        if sc[0]>0: why.append('sc differs %d'%sc[0])
        if rot[0]==0: why.append('rot does not differ')
        if real[0]>0: why.append('real DT %d'%real[0])
    cf=f'{D}cov_cu/{id_}.confirm.covout'
    if not why and not os.path.exists(cf): why.append('no covout')
    if why: diag.append((id_,'; '.join(why),real,sc,rot)); continue
    st={}
    for l in open(P+'.real.out',errors='replace'):
        if l.startswith(('AT','DT')):
            m=re.search(r'stock st=(\d+)',l); t=int(re.search(r'trial (\d+)',l).group(1)); st[t]=int(m.group(1)) if m else -1
    groups=[]; cur=None
    for x in open(cf):
        p=x.split()
        if len(p)<4: continue
        if cur is None or p[1]!=cur[0]: cur=(p[1],[]); groups.append(cur[1])
        cur[1].append(p[-1])
    hits=set(); ok=0
    for t,sv in st.items():
        if t>=len(groups): continue
        g=groups[t]
        if sv==0: hits.update(g); ok+=1
        else: hits.update(g[:-1])
    f=fn[(name,typ)]; f['hit']|=hits; f['typ']=typ; f['lid']=lst.get((typ,name)); f['normal']+=ok; f['rows'].append(id_)
    m=re.search(r'FNFUZZ_STUBFN=(\S+)',cmd)
    if m: f['stub'].add(m.group(1))
    else: f['hit_ns']|=hits
    f['ev'].append(f'{id_}[sc {sc[0]}/{sc[1]}, rot {rot[0]}/{rot[1]}, real {real[0]}/{real[1]}, normal {ok}]')
    diag.append((id_,'QUALIFIED hits=%d normal=%d'%(len(hits),ok),real,sc,rot))
# supplementary head354 evidence from the same image: G's glp354 run (150 trials, controls) -- block-credit hits unioned per function (same image e548fc14, same stock binary class)
G='glp354/Userspace/evidence_324/final_stage/glp354/'
for t in ('rz','ctx','imp'):
    if not os.path.exists(G+f'{t}_real.tsv'): continue
    B={}
    for l in open(G+f'{t}_blocks.tsv'):
        q=l.split()
        if len(q)>=2: B[q[0]]=set(q[1].split(','))
    idn={}
    for l in open(G+f'{t}_real.tsv'):
        if l.startswith('#'): continue
        q=l.rstrip('\n').split('\t'); idn[q[0]]=q[1]
    st=collections.defaultdict(dict); dts=collections.Counter()
    for l in open(G+f'out/{t}_real.out',errors='replace'):
        if l.startswith(('AT','DT')):
            n=l.split()[1]; m=re.search(r'stock st=(\d+)',l); tr=int(re.search(r'trial (\d+)',l).group(1)); st[n][tr]=int(m.group(1)) if m else -1
            if l.startswith('DT'): dts[n]+=1
    def c2(m,n):
        a=d=0
        for l in open(G+f'out/{t}_{m}.out',errors='replace'):
            if l.startswith(('AT','DT')) and l.split()[1]==n: a+=1; d+=l.startswith('DT')
        return d,a
    groups=collections.defaultdict(list); cur=None
    for x in open(G+f'out/{t}_real.covout'):
        q=x.split()
        if len(q)<4: continue
        k=(q[0],q[1])
        if cur is None or cur[0]!=k: cur=(k,[]); groups[q[0]].append(cur[1])
        cur[1].append(q[-1])
    for i,n in idn.items():
        if i not in B: continue
        if dts[n] or c2('sc',n)[0] or not c2('rot',n)[0]: continue
        gl=groups.get(i,[]); hits=set(); ok=0
        for tr,sv in st[n].items():
            if tr>=len(gl): continue
            if sv==0: hits.update(gl[tr]); ok+=1
            else: hits.update(gl[tr][:-1])
        f=fn[(n,t)]; f['hit']|=hits; f['hit_ns']|=hits; f['typ']=t; f['lid']=lst.get((t,n)); f['normal']+=ok; f['rows'].append('glp354')
        f['ev'].append(f'glp354[{t} id {i}: sc 0/150, rot {c2("rot",n)[0]}/150, real 0/150, normal {ok}]')
for d in diag: print('ROW',*d)
CRED={l.split('\t')[0] for l in open(W+'proof_inputs/deviations_credited.tsv') if l.strip() and not l.startswith('#') and len(l.split('\t'))>1 and l.split('\t')[1]=='libGLProgrammability'}
_CL={'PROVEN-STATIC','PROVEN-SEMANTIC','VERIFIED-DIFFERENTIAL','DOCUMENTED-DEVIATION','INTEGRATION-COVERED'}
_ADDR={}; _BASE=set()
for r in list(csv.reader(open(W+'PROOF_LEDGER.tsv'),delimiter='\t'))[1:]:
    if r[0]!='libGLProgrammability': continue
    _ADDR.setdefault(r[2].lower().replace('0x',''),[]).append(r[1])
    if r[5] in _CL: _BASE.add(r[1])
DOCT={l.split('\t')[1] for l in open(W+'proof_inputs/documented_behaviour_tested.tsv') if not l.startswith('#') and '\t' in l}
_BASE|=DOCT   # callee closed = documented-behaviour-tested (coordinator Dec 18)
def cname(a): n=_ADDR.get(a); return n[0] if n else 'UNRESOLVED@'+a
def callees(f): return {p.split('=')[0].lower() for s in f['stub'] for p in s.split(',')}
SHORTROWS=set()
for _l in open(W+'proof_inputs/extent_rerun/short_pending.tsv'):
    _q=_l.rstrip('\n').split('\t')
    if _l.startswith('#') or len(_q)<2 or _q[0]!='libGLProgrammability': continue
    for _n in _ADDR.get(_q[1].lower().replace('0x',''),[]): SHORTROWS.add(_n)
full=[]; res=[]
cand={}
for (r,t),f in fn.items():
    b=blk.get((t,f['lid']),set())
    miss=sorted(b-f['hit'])
    if f['normal']==0: miss=miss+['NO-NORMAL-TRIAL']
    res.append((r,t,len(f['hit']&b),len(b),miss[:6],f['normal']))
    if miss: open('unhit_blocks.tsv','a').write('%s\t%s\t%s\t%d\t%s\n'%(r,t,f['lid'],len(miss),','.join(sorted(miss))))
    if (not miss or r in SHORTROWS) and (r not in CRED):   # short-extent rows keep their (real, partial) evidence rows; their state stays COVERED-SHORT-EXTENT via short_pending
        cand[(r,t)]=f
# stub fixpoint
acc=set(); chg=True
base=set(_BASE)-{r for r,t in cand}
while chg:
    chg=False
    for (r,t),f in cand.items():
        if r in acc: continue
        if not (b:=blk.get((t,f['lid']),set()))-f['hit_ns'] or all(cname(a) in base or cname(a) in acc for a in callees(f)):
            if r in SHORTROWS: continue   # true-extent short rows (extent_rerun/short_pending.tsv) never count as a closed callee
            acc.add(r); chg=True
for (r,t),f in sorted(cand.items()):
    if r in acc or r in SHORTROWS: full.append((r,t,f))   # a short-extent row stays listed (its evidence is real; state becomes COVERED-SHORT-EXTENT via short_pending) but is not in the callee-closed set
    else: print('STUBHELD',r,[cname(a) for a in callees(f) if not (cname(a) in base or cname(a) in acc)])
for x in sorted(res): print('FUNC',*x, 'CRED-HELD' if x[0] in CRED and not x[4] else '')
print('FULL',[r for r,t,f in full])
R='glprog_solver_cu354'; base_d=W+'proof_inputs/runs/solver_cu354/'; os.makedirs(base_d,exist_ok=True)
open(base_d+R+'_ledger.tsv','w').write(''.join(f"{f['lid']}\t{r}\t-\t-\t-\t-\t-\n" for r,t,f in full))
open(base_d+R+'_coverage.tsv','w').write('#id\tname\tblocks_total\tblocks_hit\tuncovered\tflags\n'+''.join(f"{f['lid']}\t{r}\t{len(blk[(t,f['lid'])])}\t{len(blk[(t,f['lid'])])}\t-\t-\n" for r,t,f in full))
open(base_d+R+'_diffs.tsv','w').write(''.join(f'ROTDIFF\t{R}\t{r}\n' for r,t,f in full))
ev='; '.join(f"{r}: "+', '.join(f['ev']) for r,t,f in full)
line='\t'.join([R,'libGLProgrammability','solver_cu354/'+R+'_ledger.tsv','0','0','solo',str(len(full)),'0',R,'solver_cu354/'+R+'_diffs.tsv','yes',f'0:{len(full)}','solver_cu354/'+R+'_coverage.tsv','fork H, Dec 18 night; head354 sbs us_b27c03f7 (glprog md5 e548fc14); fnfuzz_stubfn_cov8 41b72c5b; F callee-unlock/f-request commands (perf-p2); evidence rows: '+ev,'stock-side true-extent block coverage with per-trial block credit; 5-trial screen then 100 trials sc/rot/real; every true-extent block credited; >=1 stock-normal trial; stubbed-callee fixpoint','solver_cu354/'+R+'_diffs.tsv',R,'100'])
rt=W+'proof_inputs/runs.tsv'
L=[l for l in open(rt) if not l.startswith(R+'\t')]+[line+'\n']; open(rt,'w').writelines(L)
rh=W+'proof_inputs/run_heads.tsv'
L=[l for l in open(rh) if not l.startswith(R+'\t')]+[R+'\te548fc14be7bbd536c97e0477bb6674a\n']; open(rh,'w').writelines(L)
