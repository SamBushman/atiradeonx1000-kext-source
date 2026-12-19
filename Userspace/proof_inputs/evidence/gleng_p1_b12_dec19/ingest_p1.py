import sys,os,shutil,subprocess
# ingest_p1.py TAG PULLDIR BLOCKS  -> runs/gleng_<TAG>/ + rows for runs.tsv, run_heads.tsv, per-trial credit
tag,pd,blk=sys.argv[1:4]
R='../wt/Userspace/proof_inputs'
run='gleng_'+tag
res=subprocess.run(['python3','an_gleng.py',pd+'/ledger.tsv',pd+'/head.out',pd+'/covout.txt',blk,pd+'/same.out',pd+'/rot.out'],capture_output=True,text=True).stdout.strip().split('\n')
rows=[l.split('\t') for l in res if l]
d=R+'/runs/'+run; os.makedirs(d,exist_ok=True)
led=[l for l in open(pd+'/ledger.tsv')]
cov=['#id\tname\tblocks_total\tblocks_hit\tuncovered\tflags\n']; diffs=[]; ledrows=[]; credited=[]
for nm,rid,nb,nh,why,nu,unc,allb in rows:
    ok = (why=='ok')
    if ok:
        cov.append('\t'.join([rid,nm,nb,nh,unc,'-'])+'\n'); diffs.append('ROTDIFF\t%s\t%s\n'%(run,nm))
        if int(nu)==0: credited.append(nm)
    else:
        cov.append('\t'.join([rid,nm,nb,'0',allb,'-'])+'\n')   # failed the qualifying rule: no credit
    ledrows.append('\t'.join([rid,nm,'-','-','-','-','-'])+'\n')
open(d+'/%s_ledger.tsv'%run,'w').writelines(ledrows)
open(d+'/%s_coverage.tsv'%run,'w').writelines(cov)
open(d+'/%s_diffs.tsv'%run,'w').writelines(diffs)
shutil.copy(pd+'/head.out',d+'/head.out.txt') if os.path.getsize(pd+'/head.out')<4e6 else None
print(run,len(rows),'rows;',len(credited),'full credit;',sum(1 for r in rows if r[4]=='ok'),'rule-ok;',sum(1 for r in rows if r[4]!='ok'),'rule-fail')
open('p1_%s_credited.txt'%tag,'w').write('\n'.join(credited)+'\n')
open('p1_%s_res.tsv'%tag,'w').write('\n'.join('\t'.join(r) for r in rows)+'\n')
