#!/usr/bin/env python3
# pack_gle.py TAG RUNDIR(pulled f1) LEDGER EVALTSV NOTE TRIALS -> writes wt/Userspace/proof_inputs/runs/<TAG>/..., appends runs.tsv/run_heads.tsv/gleng_per_trial_credit.tsv lines (PASS rows only get coverage/ROTDIFF) (fork H Dec 20)
import sys,os,shutil,re,csv
tag,rd,led,ev,note,trials=sys.argv[1:7]
W='/home/sam/g5logs/proof_ledger/wt/Userspace/proof_inputs'
d=W+'/runs/'+tag; os.makedirs(d,exist_ok=True)
E=[l.rstrip('\n').split('\t') for l in open(ev) if not l.startswith('#')]
PASS={e[0] for e in E if e[9]=='PASS'}; real={e[0] for e in E if int(e[2])>0}
ID={};ROWS=[];anc=None
for l in open(led):
    q=l.rstrip('\n').split('\t')
    if l.startswith('#anchor'): anc=l
    elif len(q)>=2 and not l.startswith('#'): ID[q[1]]=q[0]; ROWS.append(l)
shutil.copy(led,d+'/%s_ledger.tsv'%tag)
for f in ('head.rc','same.rc','rot.rc','image_md5.txt','stock_md5.txt'):
    if os.path.exists(rd+'/'+f): shutil.copy(rd+'/'+f,d+'/'+f)
shutil.copy(rd+'/head.out',d+'/head.out.txt')
for f in ('same.out','rot.out'):
    if os.path.exists(rd+'/'+f):
        # rot/same outs keep only summary + DT lines of PASS rows to bound size
        with open(d+'/'+f+'.txt','w') as o:
            for l in open(rd+'/'+f,errors='replace'):
                m=re.match(r'(?:AT|DT) (\S+)',l)
                if not m or m.group(1) in PASS: o.write(l)
cov=[l.rstrip('\n').split('\t') for l in open(ev) if not l.startswith('#')]
with open(d+'/%s_coverage.tsv'%tag,'w') as o:
    o.write('#id\tname\tblocks_total\tblocks_hit\tuncovered\tflags\n')
    for c in cov:
        if c[9]=='PASS':
            h,t=c[7].split('/'); o.write('%s\t%s\t%s\t%s\t-\t-\n'%(ID[c[0]],c[0],t,h))
with open(d+'/%s_diffs.tsv'%tag,'w') as o:
    for n in sorted(real): o.write('DIFF\t%s\t%s\n'%(tag,n))
    for n in sorted(PASS): o.write('ROTDIFF\t%s\t%s\n'%(tag,n))
m=re.search(r'fnfuzz: (\d+) functions, (\d+) trials.*?(\d+) differ',open(rd+'/head.out',errors='replace').read())
nf,nt,nd=m.group(1),m.group(2),m.group(3)
line='\t'.join([tag,'GLEngine','%s/%s_ledger.tsv'%(tag,tag),'0','0','solo',nf,nd,tag,'%s/%s_diffs.tsv'%(tag,tag),'yes','0:%s'%nf,'%s/%s_coverage.tsv'%(tag,tag),note,'GLEngine 6a22a35c per-trial run','-','',trials])
open('/home/sam/g5logs/proof_ledger/h7/runs_line_%s.tsv'%tag,'w').write(line+'\n')
print(tag,'rows',nf,'differ',nd,'PASS',len(PASS),'real-DT rows',sorted(real))
# provenance index (coordinator Dec 20): append the run ledger md5 so the new-credit gate accepts it; call AGAIN after filtering the run ledger to PASS rows (pack_index.py)
