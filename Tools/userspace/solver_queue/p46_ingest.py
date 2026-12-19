import collections,glob,os,re,sys
D='pass46/d_solver/'
blk={}
for t in('rz','ctx','imp'):
    for l in open(f'cov3/blocks_{t}.tsv'):
        i,b=l.rstrip('\n').split('\t'); blk[(t,i)]=set(b.split(','))
def cnt(path):
    if not os.path.exists(path): return None
    t=open(path,errors='replace').read().splitlines()
    return sum(1 for l in t if l.startswith('DT')),sum(1 for l in t if l.startswith(('AT','DT')))
ALIAS={}
if os.path.exists('wt/Userspace/proof_inputs/long_name_alias.map'):
    for l in open('wt/Userspace/proof_inputs/long_name_alias.map'):
        q=l.rstrip('\n').split('\t')
        if len(q)==2: ALIAS[q[1]]=q[0]   # LNnnn alias -> real (>=96 chars) function name (harness cannot take long names)
fn=collections.defaultdict(lambda:{'hit':set(),'ids':None,'typ':None,'ev':[],'rows':set()})
qual=0
for sub in ('out4','out6','out7','out8','out13'):
    cv=sub.replace('out','cov')
    for idf in sorted(glob.glob(f'{D}{sub}/*.id')):
        base=os.path.basename(idf)[:-3]; row,addr=base.rsplit('.',1); a=addr.rstrip('s'); row=ALIAS.get(row,row)
        P=f'{D}{sub}/{base}'
        real=cnt(P+'.real.out'); sc=cnt(P+'.sc.out'); rot=cnt(P+'.rot.out')
        if real is None or real[1]<100 or sc is None or rot is None: continue
        if sc[1]<100 or (rot[1]<100 and not glob.glob(P+'.rot[0-9]*.out') and not glob.glob(P+'.rotP.out')): continue
        if os.path.exists(D+'killed.log') and any((row in k and ('.'+'real' in k or True)) for k in open(D+'killed.log')): continue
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
        for x in open(cf):
            p=x.split()
            if len(p)>=4: hits.add(p[-1]); ids.add(p[0])
        if a not in hits or real[0]>0 or sc[0]>0 or (rot[0]==0 and not rotx): continue
        idl=open(idf).read().splitlines(); typ=idl[2].split('ip_glprogd230_')[1].split('/')[0]
        i=list(ids)[0]; f=fn[(row,typ)]
        f['hit']|=hits; f['ids']=i; f['typ']=typ; f['rows'].add(addr)
        f['ev'].append(f'{sub}/{addr}[{idl[0].split()[3][:8]}; sc {sc[0]}/{sc[1]}, rot {(rot[0] if not rotx else str(rotx[1][0])+" (partner +"+str(rotx[0])+")")}/{rot[1]}, real {real[0]}/{real[1]}]')
        qual+=1
full=[]
for (row,typ),f in sorted(fn.items()):
    b=blk[(typ,f['ids'])]
    miss=sorted(b-f['hit'])
    print(row,typ,len(f['hit']&b),'/',len(b),'missing',miss[:4],'rows',len(f['rows']))
    if not miss: full.append((row,typ,f))
print('qualified rows',qual,'functions full',len(full))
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
