import sys,re,os,subprocess
os.chdir(os.path.expanduser('~/rung3/gld6'))
OUT={'FNFUZZ_LISTDIFFS','FNFUZZ_TRIALLOG_EVERY','FNFUZZ_TRIALLOG','FNFUZZ_COVBLOCKS','FNFUZZ_COVOUT','FNFUZZ_VERBOSE'}
def parse(f):
    d={}
    for l in open(f):
        p=l.rstrip('\n').split('\t')
        if len(p)<2: continue
        toks=p[0].split(); env={t.split('=',1)[0]:t.split('=',1)[1] for t in toks if t.startswith('FNFUZZ_')}
        rest=[t for t in toks if not t.startswith('FNFUZZ_')]
        d[p[1]]=(env,rest)
    return d
pairs=[('fi_cmds_1d30.tsv','fi_cmds_rot_1d30.tsv'),('fi_cmds_1d30_n.tsv','fi_cmds_rot_1d30_n.tsv'),('fi_cmds_1d30_fault.tsv','fi_cmds_rot_1d30_fault.tsv'),('fi_cmds_1d30_fault.tsv','fi_cmds_rotA_1d30_fault.tsv'),
('fisib_cmds_1d30.tsv','fisib_cmds_rot_1d30.tsv'),('fisib_cmds_1d30_n.tsv','fisib_cmds_rot_1d30_n.tsv'),('fisib_cmds_1d30_n.tsv','fisib_cmds_rotD_1d30_n.tsv'),('fisib_cmds_1d30_n.tsv','fisib_cmds_rotM_1d30_n.tsv')]
tot=0;bad=0
for h,r in pairs:
    H=parse(h);R=parse(r);n=0;b=0
    for sp,(re_,rr) in R.items():
        if sp not in H: print('NOHEAD',r,sp); b+=1; continue
        he,hr=H[sp]; n+=1
        de=[k for k in set(he)|set(re_) if k not in OUT and he.get(k)!=re_.get(k)]
        # rest = binary, ledger, stock img, rebuilt img, trials: ledger name may differ (rot ledger) - compare others
        hr2=[x for i,x in enumerate(hr) if i!=1]; rr2=[x for i,x in enumerate(rr) if i!=1]
        if de or hr2!=rr2: b+=1; print('DIFF',r,sp,de,hr2 if hr2!=rr2 else '',rr2 if hr2!=rr2 else '')
    print('%s vs %s: %d specs compared, %d differ'%(r,h,n,b)); tot+=n; bad+=b
print('TOTAL',tot,'compared',bad,'differ')
